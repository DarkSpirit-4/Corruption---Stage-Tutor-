#include "TDSEnemy.h"
#include "TDSBullet.h"
#include "TDSGameState.h"
#include "TDSPlayer.h"
#include "SpawnQueue.h"
#include "Core/GameObject.h"
#include "Core/Scene.h"
#include <cmath>

static constexpr float PI = 3.14159265f;

namespace TopDown {

    void TDSEnemy::TakeDamage(float dmg)
    {
        if (dead) return;
        hp -= dmg;
        if (hp <= 0.f)
        {
            dead = true;
            TDSGameState::Get().score += score;
        }
    }

    // Trouve le joueur dans la scène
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

    void TDSEnemy::ChasePlayer(float dt)
    {
        Maths::Vector2f playerPos;
        Scene* scene = GetOwner()->GetScene();
        if (!FindPlayer(scene, playerPos)) return;

        Maths::Vector2f pos = GetOwner()->GetPosition();
        float dx = playerPos.x - pos.x;
        float dy = playerPos.y - pos.y;
        float dist = std::sqrt(dx * dx + dy * dy);
        if (dist < 1.f) return;

        angle = std::atan2(dy, dx) * 180.f / PI;
        pos.x += (dx / dist) * speed * dt;
        pos.y += (dy / dist) * speed * dt;
        GetOwner()->SetPosition(pos);
    }

    void TDSEnemy::ShootAtPlayer(float dt)
    {
        Maths::Vector2f playerPos;
        Scene* scene = GetOwner()->GetScene();
        if (!FindPlayer(scene, playerPos)) return;

        shootTimer += dt;
        if (shootTimer < shootRate) return;
        shootTimer = 0.f;

        Maths::Vector2f pos = GetOwner()->GetPosition();
        float dx = playerPos.x - pos.x;
        float dy = playerPos.y - pos.y;
        float dist = std::sqrt(dx * dx + dy * dy);
        if (dist < 1.f) return;

        Maths::Vector2f dir = { dx / dist, dy / dist };
        angle = std::atan2(dy, dx) * 180.f / PI;

        // Shooter tire 3 balles en éventail
        int count = (type == TDSEnemyType::Tank) ? 5 : 3;
        float spread = (type == TDSEnemyType::Tank) ? 20.f : 12.f;

        for (int i = 0; i < count; i++)
        {
            float baseAngle = std::atan2(dy, dx);
            float offset = (i - count / 2) * spread * PI / 180.f;
            float a = baseAngle + offset;
            Maths::Vector2f d = { std::cos(a), std::sin(a) };

            static int eid = 0;
            TowerDefence::SpawnQueue::Get().Push([scene, pos, d, eid_val = eid++]()
                {
                    GameObject* obj = scene->CreateGameObject("EBullet_" + std::to_string(eid_val));
                    obj->SetPosition(pos);
                    auto* b = obj->CreateComponent<TDSBullet>();
                    b->direction = d;
                    b->speed = 200.f;
                    b->isEnemy = true;
                    b->radius = 6.f;
                    b->damage = 1.f;
                });
        }
    }

    void TDSEnemy::Update(float dt)
    {
        if (dead || done || TDSGameState::Get().gameOver) return;

        Maths::Vector2f pos = GetOwner()->GetPosition();
        if (pos.y > 700.f) { done = true; return; }

        if (type == TDSEnemyType::Chaser)
            ChasePlayer(dt);
        else
        {
            // Shooter et Tank : descendent lentement et tirent
            pos.y += 30.f * dt;
            GetOwner()->SetPosition(pos);
            ShootAtPlayer(dt);

            // Mise à jour de l'angle vers le joueur
            Maths::Vector2f playerPos;
            FindPlayer(GetOwner()->GetScene(), playerPos);
            float dx = playerPos.x - pos.x;
            float dy = playerPos.y - pos.y;
            angle = std::atan2(dy, dx) * 180.f / PI;
        }
    }

    void TDSEnemy::Render(sf::RenderWindow* window)
    {
        if (dead || done) return;
        Maths::Vector2f pos = GetOwner()->GetPosition();

        if (texture)
        {
            const sf::Texture& tex = texture->GetTexture();
            sf::Vector2u texSz = tex.getSize();
            sf::Sprite sprite(tex);
            sprite.setOrigin({ texSz.x / 2.f, texSz.y / 2.f });
            sprite.setPosition({ pos.x, pos.y });
            float s = (radius * 2.f) / static_cast<float>(texSz.x);
            sprite.setScale({ s, s });
            sprite.setRotation(sf::degrees(angle + 90.f));

            // Teinte rouge si Tank
            if (type == TDSEnemyType::Tank)
                sprite.setColor(sf::Color(255, 160, 160));
            window->draw(sprite);
        }
        else
        {
            sf::Color col = type == TDSEnemyType::Chaser ? sf::Color(220, 60, 60) :
                type == TDSEnemyType::Shooter ? sf::Color(220, 140, 40) :
                sf::Color(160, 40, 200);
            sf::CircleShape body(radius);
            body.setOrigin({ radius, radius });
            body.setPosition({ pos.x, pos.y });
            body.setFillColor(col);
            body.setOutlineColor(sf::Color::White);
            body.setOutlineThickness(2.f);
            window->draw(body);
        }

        // Barre de vie
        float barW = radius * 2.f;
        float barX = pos.x - radius;
        float barY = pos.y - radius - 10.f;
        sf::RectangleShape bgBar({ barW, 5.f });
        bgBar.setPosition({ barX, barY });
        bgBar.setFillColor(sf::Color(60, 20, 20));
        window->draw(bgBar);

        float ratio = std::max(0.f, hp / maxHp);
        sf::RectangleShape hpBar({ barW * ratio, 5.f });
        hpBar.setPosition({ barX, barY });
        hpBar.setFillColor(sf::Color(80, 220, 80));
        window->draw(hpBar);
    }

    void TDSEnemy::Present()
    {
        if (dead || done) GetOwner()->MarkForDeletion();
    }

}