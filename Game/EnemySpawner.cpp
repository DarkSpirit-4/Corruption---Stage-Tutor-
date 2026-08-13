#include "EnemySpawner.h"
#include "Enemy.h"
#include "CorruptionGauge.h"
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

// Fait apparaître un ennemi sur une hauteur aléatoire, allant vers la gauche ou vers la droite dépendant de son écran d'apparition

namespace
{
    float RandomFloat(const float _min, const float _max)
    {
        return _min + static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX) * (_max - _min);
    }
}

void EnemySpawner::Update(const float _delta_time)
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

    const bool spawn_from_left = (std::rand() % 2) == 0;
    const float y = RandomFloat(40.f, screen_height - 40.f);

    Maths::Vector2f spawn_position;
    Maths::Vector2f move_direction;

    if (spawn_from_left)
    {
        spawn_position = Maths::Vector2f(-40.f, y);
        move_direction = Maths::Vector2f(1.f, 0.f);
    }
    else
    {
        spawn_position = Maths::Vector2f(screen_width + 40.f, y);
        move_direction = Maths::Vector2f(-1.f, 0.f);
    }

    if (GameObject* enemy = scene->CreateGameObject("Enemy"))
    {
        enemy->SetPosition(spawn_position);
        enemy->SetScale(Maths::Vector2f(0.12f, 0.12f));

        AssetsModule* assets = Engine::GetInstance()->GetModuleManager()->GetModule<AssetsModule>();
        if (assets)
        {
            Texture* enemy_texture = assets->LoadAsset<Texture>("Eye.png");
            if (enemy_texture)
                enemy->CreateComponent<SpriteRenderer>(enemy_texture);
        }

        auto* col = enemy->CreateComponent<SquareCollider>();
        col->SetWidth(35.f);
        col->SetHeight(35.f);

        auto* enemy_component = enemy->CreateComponent<Enemy>();
        enemy_component->moveDirection = move_direction;
        enemy_component->moveSpeed = 50.f;
        enemy_component->maxHealth = 5;
        enemy_component->currentHealth = 5;
        enemy_component->fireRate = 3.f;
    }
}