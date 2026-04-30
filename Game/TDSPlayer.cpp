#include "TDSPlayer.h"
#include "TDSBullet.h"
#include "TDSGameState.h"
#include "Core/GameObject.h"
#include "Core/Scene.h"
#include "Modules/InputModule.h"
#include "Engine.h"
#include "ModuleManager.h"
#include "Modules/SceneModule.h"
#include "SpawnQueue.h"
#include <cmath>
#include <SFML/Graphics.hpp>

static constexpr float PI = 3.14159265f;

namespace TopDown {

    void TDSPlayer::Start()
    {
        GetOwner()->SetPosition({ 500.f, 450.f });
    }

    void TDSPlayer::TakeHit(float dmg)
    {
        if (hitCooldown > 0.f) return;
        hp -= dmg;
        hitCooldown = 1.5f;
        TDSGameState::Get().lives = static_cast<int>(hp);
        if (hp <= 0.f)
            TDSGameState::Get().gameOver = true;
    }

    void TDSPlayer::HandleMovement(float dt)
    {
        Maths::Vector2f move = { 0.f, 0.f };

        // ZQSD + flèches
        if (InputModule::GetKey(sf::Keyboard::Key::Z) ||
            InputModule::GetKey(sf::Keyboard::Key::Up))    move.y -= 1.f;
        if (InputModule::GetKey(sf::Keyboard::Key::S) ||
            InputModule::GetKey(sf::Keyboard::Key::Down))  move.y += 1.f;
        if (InputModule::GetKey(sf::Keyboard::Key::Q) ||
            InputModule::GetKey(sf::Keyboard::Key::Left))  move.x -= 1.f;
        if (InputModule::GetKey(sf::Keyboard::Key::D) ||
            InputModule::GetKey(sf::Keyboard::Key::Right)) move.x += 1.f;

        float len = std::sqrt(move.x * move.x + move.y * move.y);
        if (len > 0.f) { move.x /= len; move.y /= len; }

        Maths::Vector2f pos = GetOwner()->GetPosition();
        pos.x = std::max(radius, std::min(1000.f - radius, pos.x + move.x * speed * dt));
        pos.y = std::max(radius, std::min(600.f - radius, pos.y + move.y * speed * dt));
        GetOwner()->SetPosition(pos);
    }

    void TDSPlayer::HandleAiming()
    {
        Maths::Vector2i mouse = InputModule::GetMousePosition();
        Maths::Vector2f pos = GetOwner()->GetPosition();
        float dx = mouse.x - pos.x;
        float dy = mouse.y - pos.y;
        angle = std::atan2(dy, dx) * 180.f / PI;
    }

    void TDSPlayer::Shoot()
    {
        Scene* scene = GetOwner()->GetScene();
        Maths::Vector2f pos = GetOwner()->GetPosition();
        float rad = angle * PI / 180.f;

        Maths::Vector2f dir = { std::cos(rad), std::sin(rad) };

        static int bid = 0;
        TowerDefence::SpawnQueue::Get().Push([scene, pos, dir, bid_val = bid++]()
            {
                GameObject* obj = scene->CreateGameObject("PBullet_" + std::to_string(bid_val));
                obj->SetPosition({ pos.x + dir.x * 30.f, pos.y + dir.y * 30.f });
                auto* b = obj->CreateComponent<TDSBullet>();
                b->direction = dir;
                b->speed = 700.f;
                b->isEnemy = false;
                b->radius = 5.f;
            });
    }

    void TDSPlayer::HandleShooting(float dt)
    {
        fireTimer += dt;
        bool shooting = InputModule::GetMouseButton(sf::Mouse::Button::Left) ||
            InputModule::GetKey(sf::Keyboard::Key::Space);

        if (shooting && fireTimer >= fireRate)
        {
            Shoot();
            fireTimer = 0.f;
        }
    }

    void TDSPlayer::Update(float dt)
    {
        if (TDSGameState::Get().gameOver) return;
        if (hitCooldown > 0.f) hitCooldown -= dt;
        HandleMovement(dt);
        HandleAiming();
        HandleShooting(dt);
    }

    void TDSPlayer::Render(sf::RenderWindow* window)
    {
        // Clignotement si invincible
        if (hitCooldown > 0.f && static_cast<int>(hitCooldown * 8) % 2 == 0) return;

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
            window->draw(sprite);
        }
        else
        {
            // Fallback sans texture
            sf::CircleShape body(radius);
            body.setOrigin({ radius, radius });
            body.setPosition({ pos.x, pos.y });
            body.setFillColor(sf::Color(80, 160, 255));
            body.setOutlineColor(sf::Color::White);
            body.setOutlineThickness(2.f);
            window->draw(body);
        }
    }

}