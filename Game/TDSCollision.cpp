#include "TDSCollision.h"
#include "TDSBullet.h"
#include "TDSEnemy.h"
#include "TDSBoss.h"
#include "TDSPlayer.h"
#include "TDSDrop.h"
#include "TDSParticle.h"
#include "TDSGameState.h"
#include "SpawnQueue.h"
#include "Core/Scene.h"
#include "Core/GameObject.h"
#include <cmath>
#include <cstdlib>

namespace TopDown {

    static float Dist(Maths::Vector2f a, Maths::Vector2f b)
    {
        float dx = a.x - b.x, dy = a.y - b.y;
        return std::sqrt(dx * dx + dy * dy);
    }

    // Chance de drop à la mort d'un ennemi
    static void TrySpawnDrop(Scene* scene, Maths::Vector2f pos, bool isBoss = false)
    {
        if (isBoss) return; // le boss gère ses propres drops

        int roll = std::rand() % 100;
        DropType dt;
        bool spawn = true;

        if (roll < 15) dt = DropType::Health;
        else if (roll < 30) dt = DropType::Ammo;
        else if (roll < 35) dt = DropType::ScoreMultiplier;
        else if (roll < 38) dt = DropType::Shotgun;
        else if (roll < 40) dt = DropType::MachineGun;
        else                spawn = false;

        if (!spawn) return;

        TowerDefence::SpawnQueue::Get().Push([scene, pos, dt]()
            {
                auto* obj = scene->CreateGameObject("Drop");
                obj->SetPosition(pos);
                auto* drop = obj->CreateComponent<TDSDrop>();
                drop->dropType = dt;
            });
    }

    void TDSCollision::Update(float dt)
    {
        Scene* scene = GetOwner()->GetScene();
        const auto& gos = scene->GetGameObjects();

        // Trouve joueur et système de particules
        TDSPlayer* player = nullptr;
        Maths::Vector2f     playerPos = {};
        float               playerRad = 18.f;
        TDSParticleSystem* particles = nullptr;

        for (const auto& go : gos)
        {
            if (go->IsMarkedForDeletion()) continue;
            if (!player)
            {
                player = go->GetComponent<TDSPlayer>();
                if (player) { playerPos = go->GetPosition(); playerRad = player->radius; }
            }
            if (!particles)
                particles = go->GetComponent<TDSParticleSystem>();
        }

        // Balles vs ennemis / boss / joueur
        for (const auto& go : gos)
        {
            if (go->IsMarkedForDeletion()) continue;
            auto* bullet = go->GetComponent<TDSBullet>();
            if (!bullet) continue;

            Maths::Vector2f bPos = go->GetPosition();

            if (!bullet->isEnemy)
            {
                // Balle joueur vs ennemi
                for (const auto& go2 : gos)
                {
                    if (go2->IsMarkedForDeletion()) continue;
                    auto* enemy = go2->GetComponent<TDSEnemy>();
                    if (enemy && !enemy->IsDead())
                    {
                        if (Dist(bPos, go2->GetPosition()) < bullet->radius + enemy->radius)
                        {
                            Maths::Vector2f ep = go2->GetPosition();
                            bool wasDead = false;
                            float prevHp = enemy->hp;
                            enemy->TakeDamage(bullet->damage);
                            if (particles) particles->EmitBlood(ep, 6);
                            if (!wasDead && enemy->IsDead())
                                TrySpawnDrop(scene, ep);
                            go->MarkForDeletion();
                            break;
                        }
                    }

                    // Balle joueur vs boss
                    auto* boss = go2->GetComponent<TDSBoss>();
                    if (boss && !boss->IsDead())
                    {
                        if (Dist(bPos, go2->GetPosition()) < bullet->radius + boss->radius)
                        {
                            boss->TakeDamage(bullet->damage);
                            go->MarkForDeletion();
                            break;
                        }
                    }
                }
            }
            else
            {
                // Balle ennemie vs joueur
                if (player && !player->IsDead())
                {
                    if (Dist(bPos, playerPos) < bullet->radius + playerRad)
                    {
                        player->TakeHit(bullet->damage);
                        go->MarkForDeletion();
                    }
                }
            }
        }

        // Chaser vs joueur (contact direct)
        for (const auto& go : gos)
        {
            if (go->IsMarkedForDeletion()) continue;
            auto* enemy = go->GetComponent<TDSEnemy>();
            if (!enemy || enemy->IsDead() || enemy->type != TDSEnemyType::Chaser) continue;
            if (!player || player->IsDead()) continue;

            if (Dist(go->GetPosition(), playerPos) < enemy->radius + playerRad)
            {
                Maths::Vector2f ep = go->GetPosition();
                player->TakeHit(1.f);
                enemy->TakeDamage(999.f);
                TrySpawnDrop(scene, ep);
                if (particles) particles->EmitBlood(ep, 8);
            }
        }
    }

}