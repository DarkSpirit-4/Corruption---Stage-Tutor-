#include "LaserSpawner.h"
#include "Laser.h"
#include "CorruptionGauge.h"
#include "ZoneManager.h"

#include <cstdlib>

#include "Core/GameObject.h"
#include "Core/Scene.h"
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

void LaserSpawner::Update(const float _delta_time) // Fait apparaître des Laser à intervalle régulier à partir de la zone 2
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

    auto* gauge = game_manager->GetComponent<CorruptionGauge>();
    if (!gauge || gauge->IsDepleted())
        return;

    auto* zone_manager = game_manager->GetComponent<ZoneManager>();
    if (!zone_manager || zone_manager->GetCurrentZone() < 2 || zone_manager->GetCurrentZone() >= 4)
        return; // pas de lasers avant la zone 2, ni pendant le combat de boss

    const float current_interval = (zone_manager->GetCurrentZone() >= 3) ? zone3SpawnInterval : spawnInterval;

    timer += _delta_time;

    if (timer < current_interval)
        return;

    timer = 0.f;

    const WindowModule* window_module = Engine::GetInstance()->GetModuleManager()->GetModule<WindowModule>();
    const Maths::Vector2u window_size = window_module->GetSize();

    const bool horizontal = (std::rand() % 2) == 0;

    if (GameObject* laser = scene->CreateGameObject("Laser"))
    {
        auto* laser_component = laser->CreateComponent<Laser>();
        laser_component->orientation = horizontal ? ELaserOrientation::Horizontal : ELaserOrientation::Vertical;

        laser_component->position = horizontal
            ? RandomFloat(40.f, static_cast<float>(window_size.y) - 40.f)
            : RandomFloat(40.f, static_cast<float>(window_size.x) - 40.f);

        laser_component->thickness = 24.f;
        laser_component->warningDuration = 1.5f;
        laser_component->activeDuration = 2.f;
    }
}