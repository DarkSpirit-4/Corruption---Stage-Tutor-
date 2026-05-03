#include "TDSPlayer.h"
#include "TDSBullet.h"
#include "TDSGameState.h"
#include "TDSDrop.h"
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

    void TDSPlayer::Start() {}

    void TDSPlayer::TakeHit(float dmg)
    {
        if (hitCooldown > 0.f) return;
        hp -= dmg;
        hitCooldown = 1.5f;
        TDSGameState::Get().lives = static_cast<int>(hp);
        TDSGameState::Get().TriggerShake(0.35f);
        TDSGameState::Get().TriggerFlash();
        if (hp <= 0.f)
            TDSGameState::Get().gameOver = true;
    }

    void TDSPlayer::HandleMovement(float dt)
    {
        Maths::Vector2f move = { 0.f, 0.f };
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
        float dx = move.x * speed * dt;
        float dy = move.y * speed * dt;

        if (mapRef)
        {
            float cx = dx > 0 ? pos.x + dx + radius : pos.x + dx - radius;
            if (mapRef->IsWalkable(cx, pos.y))          pos.x += dx;
            float cy = dy > 0 ? pos.y + dy + radius : pos.y + dy - radius;
            if (mapRef->IsWalkable(pos.x, cy))          pos.y += dy;
            pos.x = std::max(radius, std::min(30.f * 64.f - radius, pos.x));
            pos.y = std::max(radius, std::min(30.f * 64.f - radius, pos.y));
        }
        else { pos.x += dx; pos.y += dy; }

        GetOwner()->SetPosition(pos);
    }

    void TDSPlayer::HandleAiming()
    {
        auto* win = Engine::GetInstance()->GetModuleManager()
            ->GetModule<WindowModule>();
        if (!win || !win->GetWindow()) return;

        auto mouse = InputModule::GetMousePosition();
        sf::Vector2f world = win->GetWindow()->mapPixelToCoords({ mouse.x, mouse.y });
        Maths::Vector2f pos = GetOwner()->GetPosition();
        angle = std::atan2(world.y - pos.y, world.x - pos.x) * 180.f / PI;
    }

    void TDSPlayer::HandleReload(float dt)
    {
        auto& gs = TDSGameState::Get();

        if (gs.reloading)
        {
            gs.reloadTimer += dt;
            if (gs.reloadTimer >= gs.currentWeapon.reloadTime)
            {
                gs.currentWeapon.currentAmmo = gs.currentWeapon.maxAmmo;
                gs.reloading = false;
                gs.reloadTimer = 0.f;
            }
            return;
        }

        // R touche manuelle
        if (InputModule::GetKeyDown(sf::Keyboard::Key::R) &&
            gs.currentWeapon.currentAmmo < gs.currentWeapon.maxAmmo)
        {
            gs.reloading = true;
            gs.reloadTimer = 0.f;
        }
    }

    void TDSPlayer::Shoot()
    {
        auto& gs = TDSGameState::Get();
        if (gs.reloading) return;
        if (gs.currentWeapon.currentAmmo <= 0)
        {
            gs.reloading = true;
            gs.reloadTimer = 0.f;
            return;
        }
        gs.currentWeapon.currentAmmo--;

        Scene* scene = GetOwner()->GetScene();
        Maths::Vector2f pos = GetOwner()->GetPosition();
        float           rad = angle * PI / 180.f;
        auto* map = mapRef;
        auto            btex = bulletTex; 
        auto& weap = gs.currentWeapon;
        int             pellets = weap.pellets;
        float           spread = weap.spread;
        float           bSpeed = weap.bulletSpeed;
        float           damage = weap.damage;

        for (int i = 0; i < pellets; i++)
        {
            float offset = pellets > 1 ? (i - pellets / 2) * spread * PI / 180.f : 0.f;
            if (weap.type == WeaponType::MachineGun)
                offset += ((std::rand() % 100) - 50) * 0.001f * spread;

            float           a = rad + offset;
            Maths::Vector2f dir = Maths::Vector2f(std::cos(a), std::sin(a));

            static int bid = 0;
            TowerDefence::SpawnQueue::Get().Push(
                [scene, pos, dir, map, btex, bSpeed, damage, bid_val = bid++]()
                {
                    auto* obj = scene->CreateGameObject("PBullet_" + std::to_string(bid_val));
                    obj->SetPosition(Maths::Vector2f(pos.x + dir.x * 35.f, pos.y + dir.y * 35.f));
                    auto* b = obj->CreateComponent<TDSBullet>();
                    b->direction = dir;
                    b->speed = bSpeed;
                    b->isEnemy = false;
                    b->radius = 5.f;
                    b->damage = damage;
                    b->mapRef = map;
                    b->texture = btex;   
                });
        }
    }

    void TDSPlayer::HandlePickups()
    {
        Scene* scene = GetOwner()->GetScene();
        Maths::Vector2f myPos = GetOwner()->GetPosition();
        auto& gs = TDSGameState::Get();

        for (const auto& go : scene->GetGameObjects())
        {
            if (go->IsMarkedForDeletion()) continue;
            auto* drop = go->GetComponent<TDSDrop>();
            if (!drop || drop->collected) continue;

            Maths::Vector2f dPos = go->GetPosition();
            float dx = dPos.x - myPos.x, dy = dPos.y - myPos.y;
            float dist = std::sqrt(dx * dx + dy * dy);
            if (dist > radius + drop->radius) continue;

            drop->collected = true;

            switch (drop->dropType)
            {
            case DropType::Health:
                hp = std::min(maxHp, hp + 2.f);
                gs.lives = static_cast<int>(hp);
                break;
            case DropType::Ammo:
                gs.currentWeapon.currentAmmo = gs.currentWeapon.maxAmmo;
                gs.reloading = false;
                break;
            case DropType::ScoreMultiplier:
                gs.scoreMultiplier = 2;
                gs.multiplierTimer = 10.f;
                break;
            case DropType::Shotgun:
                gs.currentWeapon = TDSWeapon::MakeShotgun();
                break;
            case DropType::MachineGun:
                gs.currentWeapon = TDSWeapon::MakeMachineGun();
                break;
            }
        }
    }

    void TDSPlayer::HandleShooting(float dt)
    {
        auto& gs = TDSGameState::Get();
        if (gs.reloading) return;

        fireTimer += dt;
        bool shooting = InputModule::GetMouseButton(sf::Mouse::Button::Left) ||
            InputModule::GetKey(sf::Keyboard::Key::Space);

        if (shooting && fireTimer >= gs.currentWeapon.fireRate)
        {
            Shoot();
            fireTimer = 0.f;
        }
    }

    void TDSPlayer::Update(float dt)
    {
        if (TDSGameState::Get().gameOver) return;
        if (hitCooldown > 0.f) hitCooldown -= dt;

        // Multiplier timer
        auto& gs = TDSGameState::Get();
        if (gs.multiplierTimer > 0.f)
        {
            gs.multiplierTimer -= dt;
            if (gs.multiplierTimer <= 0.f)
                gs.scoreMultiplier = 1;
        }

        HandleMovement(dt);
        HandleAiming();
        HandleReload(dt);
        HandleShooting(dt);
        HandlePickups();
    }

    void TDSPlayer::Render(sf::RenderWindow* window)
    {
        if (hitCooldown > 0.f && static_cast<int>(hitCooldown * 10) % 2 == 0) return;

        Maths::Vector2f pos = GetOwner()->GetPosition();
        if (texture)
        {
            sf::Sprite sprite(texture->GetTexture());
            auto sz = texture->GetTexture().getSize();
            sprite.setOrigin({ sz.x / 2.f, sz.y / 2.f });
            sprite.setPosition({ pos.x, pos.y });
            float s = (radius * 2.5f) / static_cast<float>(sz.x);
            sprite.setScale({ s, s });
            sprite.setRotation(sf::degrees(angle));
            window->draw(sprite);
        }
        else
        {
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