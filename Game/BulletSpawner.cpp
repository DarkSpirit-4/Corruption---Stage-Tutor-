#include "BulletSpawner.h"
#include "Bullet.h"
#include "ZoneManager.h"
#include "Boss.h"

#include <cstdlib>

#include "Core/GameObject.h"
#include "Core/Scene.h"
#include "Components/SquareCollider.h"
#include "Components/SpriteRenderer.h"
#include "Assets/Texture.h"
#include "Modules/AssetsModule.h"
#include "Modules/WindowModule.h"
#include "Engine.h"
#include "ModuleManager.h"
#include "CorruptionGauge.h"

namespace
{
    float RandomFloat(const float _min, const float _max)
    {
        return _min + static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX) * (_max - _min);
    }
}

void BulletSpawner::Update(const float _delta_time) // Fait apparaître des projectiles depuis les 4 bords de l'écran à intervalle régulier
{
    GameObject* owner = GetOwner();
    if (!owner)
        return;

    Scene* scene = owner->GetScene();
    if (!scene)
        return;

    GameObject* game_manager = scene->FindGameObject("GameManager");
    if (!game_manager)
        return;

    auto* zone_manager = game_manager->GetComponent<ZoneManager>();
    const bool in_boss_zone = zone_manager && zone_manager->GetCurrentZone() >= 4;

    float effective_interval = spawnInterval;

    if (in_boss_zone)
    {
        GameObject* boss_object = scene->FindGameObject("Boss");

        if (!boss_object)
            return;

        auto* boss = boss_object->GetComponent<Boss>();

        if (boss && boss->IsDead())
            return;

        effective_interval = spawnInterval * bossSpawnMultiplier;
    }
    else
    {
        auto* gauge = game_manager->GetComponent<CorruptionGauge>();
        if (!gauge || gauge->IsDepleted())
            return;
    }

    timer += _delta_time;

    if (timer < effective_interval)
        return;

    timer = 0.f;

    const WindowModule* window_module = Engine::GetInstance()->GetModuleManager()->GetModule<WindowModule>();
    const Maths::Vector2u window_size = window_module->GetSize();
    const float screen_width = static_cast<float>(window_size.x);
    const float screen_height = static_cast<float>(window_size.y);

    // Choisit un bord de départ aléatoire (0 = haut; 1 = bas; 2 = gauche; 3 = droite).
    const int side = std::rand() % 4;

    Maths::Vector2f spawn_position;

    switch (side)
    {
    case 0:
        spawn_position = Maths::Vector2f(RandomFloat(0.f, screen_width), -20.f);
        break;
    case 1:
        spawn_position = Maths::Vector2f(RandomFloat(0.f, screen_width), screen_height + 20.f);
        break;
    case 2:
        spawn_position = Maths::Vector2f(-20.f, RandomFloat(0.f, screen_height));
        break;
    default:
        spawn_position = Maths::Vector2f(screen_width + 20.f, RandomFloat(0.f, screen_height));
        break;
    }

    // Direction vers un point aléatoire de l'écran
    const Maths::Vector2f target(RandomFloat(0.f, screen_width), RandomFloat(0.f, screen_height));
    Maths::Vector2f direction = target - spawn_position;

    const float length = direction.Magnitude();
    if (length > 0.1f)
        direction = direction / length;
    else
        direction = Maths::Vector2f(0.f, 1.f);

    if (GameObject* bullet = scene->CreateGameObject("EnemyBullet"))
    {
        bullet->SetPosition(spawn_position);
        bullet->SetScale(Maths::Vector2f(0.4f, 0.4f));

        auto* b = bullet->CreateComponent<Bullet>();
        b->direction = direction;
        b->speed = 250.f;
        b->isEnemy = true;

        AssetsModule* assets = Engine::GetInstance()->GetModuleManager()->GetModule<AssetsModule>();
        if (assets)
        {
            Texture* bullet_texture = assets->LoadAsset<Texture>("ttt.png");
            if (bullet_texture)
                bullet->CreateComponent<SpriteRenderer>(bullet_texture);
        }

        auto* col = bullet->CreateComponent<SquareCollider>();
        col->SetWidth(10.f);
        col->SetHeight(10.f);
    }
}