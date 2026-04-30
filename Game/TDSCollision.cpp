#include "TDSCollision.h"
#include "TDSBullet.h"
#include "TDSEnemy.h"
#include "TDSPlayer.h"
#include "Core/Scene.h"
#include "Core/GameObject.h"
#include <cmath>

namespace TopDown {

    static float Dist(Maths::Vector2f a, Maths::Vector2f b)
    {
        float dx = a.x - b.x, dy = a.y - b.y;
        return std::sqrt(dx * dx + dy * dy);
    }

    void TDSCollision::Update(float dt)
    {
        Scene* scene = GetOwner()->GetScene();
        const auto& gos = scene->GetGameObjects();

        // Trouve le joueur
        TDSPlayer* player = nullptr;
        Maths::Vector2f playerPos = {};
        float           playerRad = 18.f;

        for (const auto& go : gos)
        {
            if (go->IsMarkedForDeletion()) continue;
            player = go->GetComponent<TDSPlayer>();
            if (player) { playerPos = go->GetPosition(); playerRad = player->radius; break; }
        }

        for (const auto& go : gos)
        {
            if (go->IsMarkedForDeletion()) continue;
            auto* bullet = go->GetComponent<TDSBullet>();
            if (!bullet) continue;

            Maths::Vector2f bPos = go->GetPosition();

            if (!bullet->isEnemy)
            {
                // Balles joueur vs ennemis
                for (const auto& go2 : gos)
                {
                    if (go2->IsMarkedForDeletion()) continue;
                    auto* enemy = go2->GetComponent<TDSEnemy>();
                    if (!enemy || enemy->IsDead()) continue;

                    if (Dist(bPos, go2->GetPosition()) < bullet->radius + enemy->radius)
                    {
                        enemy->TakeDamage(bullet->damage);
                        go->MarkForDeletion();
                        break;
                    }
                }
            }
            else
            {
                // Balles ennemies vs joueur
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

            if (player && !player->IsDead())
            {
                if (Dist(go->GetPosition(), playerPos) < enemy->radius + playerRad)
                {
                    player->TakeHit(1.f);
                    enemy->TakeDamage(999.f);  // le chaser meurt aussi
                }
            }
        }
    }

}