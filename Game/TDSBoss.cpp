#include "TDSBoss.h"
#include "TDSBullet.h"
#include "TDSGameState.h"
#include "TDSPlayer.h"
#include "TDSDrop.h"
#include "TDSParticle.h"
#include "TDSMap.h"
#include "SpawnQueue.h"
#include "Core/GameObject.h"
#include "Core/Scene.h"
#include <cmath>
#include <cstdlib>

static constexpr float PI = 3.14159265f;

namespace TopDown {

    static Maths::Vector2f Normalize(Maths::Vector2f v)
    {
        float len = std::sqrt(v.x * v.x + v.y * v.y);
        if (len < 0.001f) return { 0.f, 0.f };
        return { v.x / len, v.y / len };
    }

    static TDSPlayer* FindPlayer(Scene* scene, Maths::Vector2f& outPos)
    {
        for (const auto& go : scene->GetGameObjects())
        {
            if (go->IsMarkedForDeletion()) continue;
            auto* p = go->GetComponent<TDSPlayer>();
            if (p) { outPos = go->GetPosition(); return p; }
        }
        return nullptr;
    }

    void TDSBoss::Start()
    {
        targetPos = GetOwner()->GetPosition();
    }

    void TDSBoss::TakeDamage(float dmg)
    {
        if (phase == BossPhase::Dead) return;
        hp -= dmg;

        // Particules à chaque hit
        Maths::Vector2f pos = GetOwner()->GetPosition();
        Scene* scene = GetOwner()->GetScene();
        for (const auto& go : scene->GetGameObjects())
        {
            auto* ps = go->GetComponent<TDSParticleSystem>();
            if (ps) { ps->EmitBlood(pos, 5); break; }
        }

        if (hp <= maxHp * 0.5f && phase == BossPhase::Phase1)
            phase = BossPhase::Phase2;

        if (hp <= 0.f)
        {
            phase = BossPhase::Dead;
            TDSGameState::Get().score += score;

            // Grosse explosion
            for (const auto& go : scene->GetGameObjects())
            {
                auto* ps = go->GetComponent<TDSParticleSystem>();
                if (ps) { ps->EmitExplosion(pos, 30); break; }
            }

            // Drops garantis
            TowerDefence::SpawnQueue::Get().Push([scene, pos]()
                {
                    auto* dropHp = scene->CreateGameObject("Drop_BossHP");
                    dropHp->SetPosition({ pos.x - 40.f, pos.y });
                    auto* d1 = dropHp->CreateComponent<TDSDrop>();
                    d1->dropType = DropType::Health;

                    auto* dropAmmo = scene->CreateGameObject("Drop_BossAmmo");
                    dropAmmo->SetPosition({ pos.x + 40.f, pos.y });
                    auto* d2 = dropAmmo->CreateComponent<TDSDrop>();
                    d2->dropType = DropType::Ammo;

                    auto* dropSG = scene->CreateGameObject("Drop_BossShotgun");
                    dropSG->SetPosition({ pos.x, pos.y - 40.f });
                    auto* d3 = dropSG->CreateComponent<TDSDrop>();
                    d3->dropType = DropType::Shotgun;
                });
        }
    }

    void TDSBoss::ChooseNewTarget()
    {
        Maths::Vector2f myPos = GetOwner()->GetPosition();
        // Cible aléatoire autour de la position actuelle
        float offX = (std::rand() % 400) - 200.f;
        float offY = (std::rand() % 400) - 200.f;
        targetPos = Maths::Vector2f(myPos.x + offX, myPos.y + offY);
        targetPos.x = std::max(100.f, std::min(1820.f, targetPos.x));
        targetPos.y = std::max(100.f, std::min(1820.f, targetPos.y));
    }

    void TDSBoss::MoveToward(Maths::Vector2f target, float dt)
    {
        Maths::Vector2f myPos = GetOwner()->GetPosition();
        Maths::Vector2f dir = Normalize({ target.x - myPos.x, target.y - myPos.y });
        float dist = std::sqrt((target.x - myPos.x) * (target.x - myPos.x) +
            (target.y - myPos.y) * (target.y - myPos.y));
        if (dist < 10.f) return;

        Maths::Vector2f delta = { dir.x * speed * dt, dir.y * speed * dt };

        if (mapRef)
        {
            Maths::Vector2f next = myPos;
            float cx = delta.x > 0 ? myPos.x + delta.x + radius : myPos.x + delta.x - radius;
            if (mapRef->IsWalkable(cx, myPos.y)) next.x += delta.x;
            float cy = delta.y > 0 ? next.y + delta.y + radius : next.y + delta.y - radius;
            if (mapRef->IsWalkable(next.x, cy)) next.y += delta.y;
            GetOwner()->SetPosition(next);
        }
        else
        {
            GetOwner()->SetPosition({ myPos.x + delta.x, myPos.y + delta.y });
        }

        angle = std::atan2(dir.y, dir.x) * 180.f / PI;
    }

    void TDSBoss::ShootSpiral()
    {
        Maths::Vector2f myPos = GetOwner()->GetPosition();
        Scene* scene = GetOwner()->GetScene();
        auto* map = mapRef;

        orbitAngle += 25.f;
        int   count = (phase == BossPhase::Phase2) ? 8 : 6;
        float step = 360.f / count;

        for (int i = 0; i < count; i++)
        {
            float a = (orbitAngle + i * step) * PI / 180.f;
            Maths::Vector2f d = { std::cos(a), std::sin(a) };
            static int sid = 0;
            TowerDefence::SpawnQueue::Get().Push([scene, myPos, d, map, s = sid++]()
                {
                    auto* obj = scene->CreateGameObject("EBoss_" + std::to_string(s));
                    obj->SetPosition(myPos);
                    auto* b = obj->CreateComponent<TDSBullet>();
                    b->direction = d;
                    b->speed = 180.f;
                    b->isEnemy = true;
                    b->radius = 7.f;
                    b->damage = 1.f;
                    b->mapRef = map;
                });
        }
    }

    void TDSBoss::ShootBurst(int count)
    {
        Maths::Vector2f myPos = GetOwner()->GetPosition();
        Maths::Vector2f playerPos;
        Scene* scene = GetOwner()->GetScene();
        auto* map = mapRef;
        FindPlayer(scene, playerPos);

        float baseA = std::atan2(playerPos.y - myPos.y, playerPos.x - myPos.x);
        float spread = 10.f * PI / 180.f;

        for (int i = 0; i < count; i++)
        {
            float a = baseA + (i - count / 2) * spread;
            Maths::Vector2f d = { std::cos(a), std::sin(a) };
            static int bid = 0;
            TowerDefence::SpawnQueue::Get().Push([scene, myPos, d, map, b = bid++]()
                {
                    auto* obj = scene->CreateGameObject("EBossB_" + std::to_string(b));
                    obj->SetPosition(myPos);
                    auto* bullet = obj->CreateComponent<TDSBullet>();
                    bullet->direction = d;
                    bullet->speed = 250.f;
                    bullet->isEnemy = true;
                    bullet->radius = 6.f;
                    bullet->damage = 1.5f;
                    bullet->mapRef = map;
                });
        }
    }

    void TDSBoss::Phase1Update(float dt)
    {
        moveTimer += dt;
        shootTimer += dt;

        // Change de cible toutes les 2s
        if (moveTimer > 2.f)
        {
            moveTimer = 0.f;
            ChooseNewTarget();
        }
        MoveToward(targetPos, dt);

        // Tir spiral toutes les 0.4s
        if (shootTimer >= 0.4f)
        {
            shootTimer = 0.f;
            ShootSpiral();
        }
    }

    void TDSBoss::Phase2Update(float dt)
    {
        moveTimer += dt;
        shootTimer += dt;

        // Plus rapide + change direction plus souvent
        if (moveTimer > 1.2f)
        {
            moveTimer = 0.f;
            Maths::Vector2f playerPos;
            FindPlayer(GetOwner()->GetScene(), playerPos);
            targetPos = playerPos;  // pourchasse le joueur en phase 2
        }
        MoveToward(targetPos, dt);

        // Tir spiral + burst
        if (shootTimer >= 0.25f)
        {
            shootTimer = 0.f;
            ShootSpiral();
        }
        if (static_cast<int>(shootTimer * 10) % 15 == 0)
        {
            ShootBurst(5);
        }
    }

    void TDSBoss::Update(float dt)
    {
        if (done || TDSGameState::Get().gameOver) return;
        if (phase == BossPhase::Dead) { done = true; return; }

        if (phase == BossPhase::Phase1) Phase1Update(dt);
        else                            Phase2Update(dt);
    }

    void TDSBoss::Render(sf::RenderWindow* window)
    {
        if (done || phase == BossPhase::Dead) return;
        Maths::Vector2f pos = GetOwner()->GetPosition();

        // Texture active selon la phase
        Texture* activeTex = (phase == BossPhase::Phase2 && textureMachine)
            ? textureMachine : texture;

        if (activeTex)
        {
            const sf::Texture& tex = activeTex->GetTexture();
            sf::Sprite sprite(tex);
            sprite.setOrigin({ tex.getSize().x / 2.f, tex.getSize().y / 2.f });
            sprite.setPosition({ pos.x, pos.y });
            float s = (radius * 2.f) / static_cast<float>(tex.getSize().x);
            sprite.setScale({ s, s });
            sprite.setRotation(sf::degrees(angle - 90.f));
            // Flash rouge en phase 2
            sprite.setColor(phase == BossPhase::Phase2
                ? sf::Color(255, 180, 180)
                : sf::Color::White);
            window->draw(sprite);
        }
        else
        {
            // Fallback cercle
            sf::Color col = (phase == BossPhase::Phase1)
                ? sf::Color(180, 0, 180) : sf::Color(255, 50, 50);
            sf::CircleShape body(radius);
            body.setOrigin({ radius, radius });
            body.setPosition({ pos.x, pos.y });
            body.setFillColor(col);
            body.setOutlineColor(sf::Color::White);
            body.setOutlineThickness(3.f);
            window->draw(body);
        }

        // Anneau clignotant en phase 2
        if (phase == BossPhase::Phase2 && static_cast<int>(shootTimer * 4) % 2 == 0)
        {
            sf::CircleShape ring(radius + 8.f);
            ring.setOrigin({ radius + 8.f, radius + 8.f });
            ring.setPosition({ pos.x, pos.y });
            ring.setFillColor(sf::Color::Transparent);
            ring.setOutlineColor(sf::Color(255, 100, 0, 180));
            ring.setOutlineThickness(4.f);
            window->draw(ring);
        }

        // Barre de vie
        float barW = radius * 4.f;
        float barX = pos.x - barW * 0.5f;
        float barY = pos.y - radius - 18.f;
        float ratio = std::max(0.f, hp / maxHp);

        sf::RectangleShape bgBar({ barW, 8.f });
        bgBar.setPosition({ barX, barY });
        bgBar.setFillColor(sf::Color(60, 0, 0));
        window->draw(bgBar);

        sf::RectangleShape hpBar({ barW * ratio, 8.f });
        hpBar.setPosition({ barX, barY });
        hpBar.setFillColor(phase == BossPhase::Phase1
            ? sf::Color(180, 0, 180) : sf::Color(255, 50, 0));
        window->draw(hpBar);
    }

    void TDSBoss::Present()
    {
        if (done) GetOwner()->MarkForDeletion();
    }

}