#include "TDSPlayer.h"
#include "TDSBullet.h"
#include "TDSGameState.h"
#include "TDSMap.h"
#include "Core/GameObject.h"
#include "Core/Scene.h"
#include "Modules/InputModule.h"
#include "Modules/WindowModule.h"
#include "Engine.h"
#include "ModuleManager.h"
#include "SpawnQueue.h"
#include <cmath>
#include <algorithm>

static constexpr float PI = 3.14159265f;

namespace TopDown {

    void TDSPlayer::Start() {
    }

    void TDSPlayer::TakeHit(float dmg) {
        if (hitCooldown > 0.f) return;
        hp -= dmg;
        hitCooldown = 1.5f;
        TDSGameState::Get().lives = static_cast<int>(hp);

        if (hp <= 0.f)
            TDSGameState::Get().gameOver = true;
    }

    void TDSPlayer::HandleMovement(float dt) {
        Maths::Vector2f move = { 0.f, 0.f };

        if (InputModule::GetKey(sf::Keyboard::Key::Z) || InputModule::GetKey(sf::Keyboard::Key::Up))    move.y -= 1.f;
        if (InputModule::GetKey(sf::Keyboard::Key::S) || InputModule::GetKey(sf::Keyboard::Key::Down))  move.y += 1.f;
        if (InputModule::GetKey(sf::Keyboard::Key::Q) || InputModule::GetKey(sf::Keyboard::Key::Left))  move.x -= 1.f;
        if (InputModule::GetKey(sf::Keyboard::Key::D) || InputModule::GetKey(sf::Keyboard::Key::Right)) move.x += 1.f;

        float len = std::sqrt(move.x * move.x + move.y * move.y);
        if (len > 0.f) { move.x /= len; move.y /= len; }

        Maths::Vector2f currentPos = GetOwner()->GetPosition();
        Maths::Vector2f nextPos = currentPos;

        float dx = move.x * speed * dt;
        float dy = move.y * speed * dt;

        if (mapRef) {
            // Collision Horizontale
            float checkX = (dx > 0) ? (currentPos.x + dx + radius) : (currentPos.x + dx - radius);
            if (mapRef->IsWalkable(checkX, currentPos.y)) {
                nextPos.x += dx;
            }

            // Collision Verticale
            float checkY = (dy > 0) ? (currentPos.y + dy + radius) : (currentPos.y + dy - radius);
            if (mapRef->IsWalkable(nextPos.x, checkY)) {
                nextPos.y += dy;
            }

            // Limites de la map
            float limitX = 30.f * 64.f;
            float limitY = 30.f * 64.f;

            nextPos.x = std::max(radius, std::min(limitX - radius, nextPos.x));
            nextPos.y = std::max(radius, std::min(limitY - radius, nextPos.y));
        }
        else {
            nextPos.x += dx;
            nextPos.y += dy;
        }

        GetOwner()->SetPosition(nextPos);
    }

    void TDSPlayer::HandleAiming() {
        ModuleManager* mm = Engine::GetInstance()->GetModuleManager();
        WindowModule* winMod = mm->GetModule<WindowModule>();

        if (winMod && winMod->GetWindow()) {
            sf::RenderWindow* window = winMod->GetWindow();
            Maths::Vector2i mousePos = InputModule::GetMousePosition();

            // permet de viser juste malgré le déplacement de la caméra
            sf::Vector2f worldPos = window->mapPixelToCoords({ mousePos.x, mousePos.y });

            Maths::Vector2f playerPos = GetOwner()->GetPosition();
            angle = std::atan2(worldPos.y - playerPos.y, worldPos.x - playerPos.x) * 180.f / PI;
        }
    }

    void TDSPlayer::Shoot() {
        Scene* scene = GetOwner()->GetScene();
        Maths::Vector2f pos = GetOwner()->GetPosition();
        float rad = angle * PI / 180.f;
        Maths::Vector2f dir = { std::cos(rad), std::sin(rad) };

        static int bid = 0;
        TowerDefence::SpawnQueue::Get().Push([scene, pos, dir, map = this->mapRef, bid_val = bid++]() {
            GameObject* obj = scene->CreateGameObject("PBullet_" + std::to_string(bid_val));
            obj->SetPosition({ pos.x + dir.x * 35.f, pos.y + dir.y * 35.f });

            auto* b = obj->CreateComponent<TDSBullet>();
            b->direction = dir;
            b->speed = 800.f;
            b->isEnemy = false;
            b->radius = 5.f;
            b->mapRef = map;
            });
    }

    void TDSPlayer::Update(float dt) {
        if (TDSGameState::Get().gameOver) return;
        if (hitCooldown > 0.f) hitCooldown -= dt;

        HandleMovement(dt);
        HandleAiming();

        fireTimer += dt;
        bool shooting = InputModule::GetMouseButton(sf::Mouse::Button::Left) || InputModule::GetKey(sf::Keyboard::Key::Space);
        if (shooting && fireTimer >= fireRate) {
            Shoot();
            fireTimer = 0.f;
        }
    }

    void TDSPlayer::Render(sf::RenderWindow* window) {
        if (hitCooldown > 0.f && static_cast<int>(hitCooldown * 10) % 2 == 0) return;

        Maths::Vector2f pos = GetOwner()->GetPosition();
        if (texture) {
            sf::Sprite sprite(texture->GetTexture());
            sprite.setOrigin({ texture->GetTexture().getSize().x / 2.f, texture->GetTexture().getSize().y / 2.f });
            sprite.setPosition({ pos.x, pos.y });
            float s = (radius * 2.5f) / static_cast<float>(texture->GetTexture().getSize().x);
            sprite.setScale({ s, s });
            sprite.setRotation(sf::degrees(angle + 90.f));
            window->draw(sprite);
        }
        else {
            sf::CircleShape body(radius);
            body.setOrigin({ radius, radius });
            body.setPosition({ pos.x, pos.y });
            body.setFillColor(sf::Color::Blue);
            window->draw(body);
        }
    }
}