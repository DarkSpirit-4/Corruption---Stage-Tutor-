#include "OrbSpawner.h"
#include "CorruptionOrb.h"
#include "CorruptionGauge.h"
#include "ZoneManager.h"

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

void OrbSpawner::Update(const float _delta_time)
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
    if (zone_manager && zone_manager->GetCurrentZone() >= 4)
        return;

    // Une seule orbe/coeur à la fois, pas de nouveau spawn tant que la précédente existe encore
    if (scene->FindGameObject("CorruptionOrb"))
        return;

    timer += _delta_time;

    if (timer < spawnInterval)
        return;

    timer = 0.f;

    const WindowModule* window_module = Engine::GetInstance()->GetModuleManager()->GetModule<WindowModule>();
    const Maths::Vector2u window_size = window_module->GetSize();

    constexpr float margin = 80.f;
    const float x = RandomFloat(margin, static_cast<float>(window_size.x) - margin);
    const float y = RandomFloat(margin, static_cast<float>(window_size.y) - margin);

    if (GameObject* orb = scene->CreateGameObject("CorruptionOrb"))
    {
        orb->SetPosition(Maths::Vector2f(x, y));
        orb->SetScale(Maths::Vector2f(1.f, 1.f));

        AssetsModule* assets = Engine::GetInstance()->GetModuleManager()->GetModule<AssetsModule>();
        if (assets)
        {
            Texture* orb_texture = assets->LoadAsset<Texture>("Heart.png");
            if (orb_texture)
                orb->CreateComponent<SpriteRenderer>(orb_texture);
        }

        auto* col = orb->CreateComponent<SquareCollider>();
        col->SetWidth(32.f);
        col->SetHeight(32.f);

        auto* orb_component = orb->CreateComponent<CorruptionOrb>();
        orb_component->maxHealth = 10;
        orb_component->currentHealth = 10;
    }
}