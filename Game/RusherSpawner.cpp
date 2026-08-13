#include "RusherSpawner.h"
#include "RusherEnemy.h"
#include "Boss.h"
#include "ZoneManager.h"
#include "CorruptionGauge.h"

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

namespace
{
    float RandomFloat(const float _min, const float _max)
    {
        return _min + static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX) * (_max - _min);
    }
}

void RusherSpawner::Update(const float _delta_time)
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
    if (!zone_manager)
        return;

    bool can_spawn = false;

    if (zone_manager->GetCurrentZone() == 3)
    {
        // Dans la troisième zone, le spawn est toujours actif tant que la jauge de corruption n'est pas à 0
        auto* gauge = game_manager->GetComponent<CorruptionGauge>();
        can_spawn = gauge && !gauge->IsDepleted();
    }
    else if (zone_manager->GetCurrentZone() >= 4)
    {
        // Pendant le combat de boss mais uniquement en phase 2, le spawn est actif
        GameObject* boss_object = scene->FindGameObject("Boss");
        if (boss_object)
        {
            auto* boss = boss_object->GetComponent<Boss>();
            can_spawn = boss && boss->GetState() == EBossState::Phase2Attacking;
        }
    }

    if (!can_spawn)
        return;

    timer += _delta_time;

    if (timer < spawnInterval)
        return;

    timer = 0.f;

    const WindowModule* window_module = Engine::GetInstance()->GetModuleManager()->GetModule<WindowModule>();
    const Maths::Vector2u window_size = window_module->GetSize();
    const float screen_width = static_cast<float>(window_size.x);
    const float screen_height = static_cast<float>(window_size.y);

    // Apparaît sur un des 4 bords de l'écran, à une position aléatoire le long de ce bord
    const int side = std::rand() % 4;
    Maths::Vector2f spawn_position;

    switch (side)
    {
    case 0:
        spawn_position = Maths::Vector2f(RandomFloat(0.f, screen_width), -30.f);
        break;
    case 1:
        spawn_position = Maths::Vector2f(RandomFloat(0.f, screen_width), screen_height + 30.f);
        break;
    case 2:
        spawn_position = Maths::Vector2f(-30.f, RandomFloat(0.f, screen_height));
        break;
    default:
        spawn_position = Maths::Vector2f(screen_width + 30.f, RandomFloat(0.f, screen_height));
        break;
    }

    if (GameObject* rusher = scene->CreateGameObject("Rusher"))
    {
        rusher->SetPosition(spawn_position);
        rusher->SetScale(Maths::Vector2f(0.9f, 0.9f));

        AssetsModule* assets = Engine::GetInstance()->GetModuleManager()->GetModule<AssetsModule>();
        if (assets)
        {
            Texture* rusher_texture = assets->LoadAsset<Texture>("Rusher.png");
            if (rusher_texture)
                rusher->CreateComponent<SpriteRenderer>(rusher_texture);
        }

        auto* col = rusher->CreateComponent<SquareCollider>();
        col->SetWidth(30.f);
        col->SetHeight(30.f);

        auto* rusher_component = rusher->CreateComponent<RusherEnemy>();
        rusher_component->maxHealth = 8;
        rusher_component->currentHealth = 8;
        rusher_component->moveSpeed = 60.f;
    }
}