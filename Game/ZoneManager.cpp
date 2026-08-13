#include "ZoneManager.h"
#include "CorruptionGauge.h"
#include "Bullet.h"
#include "Boss.h"
#include "Health.h"

#include <cstdlib>

#include "Core/GameObject.h"
#include "Core/Scene.h"
#include "Components/SquareCollider.h"
#include "Components/RectangleShapeRenderer.h"
#include "Modules/WindowModule.h"
#include "Engine.h"
#include "ModuleManager.h"

#include "Components/SpriteRenderer.h"
#include "Assets/Texture.h"
#include "Modules/AssetsModule.h"
#include "Modules/AudioModule.h"

void ZoneManager::Update(const float _delta_time)
{
    GameObject* owner = GetOwner();
    if (!owner)
        return;

    if (!gaugeRef)
    {
        gaugeRef = owner->GetComponent<CorruptionGauge>();
        if (!gaugeRef)
            return;
    }

    switch (state)
    {
    case EZoneState::Playing:
    {
        if (currentZone < 4 && gaugeRef->IsDepleted())
        {
            // A la fin de la zone, le joueur se régénère de 1pv si ce n'est pas au max et un son s'émet
            Scene* scene = owner->GetScene();
            if (scene)
            {
                if (GameObject* player_object = scene->FindGameObject("Player"))
                {
                    if (auto* health = player_object->GetComponent<Health>())
                    {
                        health->Heal(1);
                    }
                }
            }

            if (AudioModule* audio = Engine::GetInstance()->GetModuleManager()->GetModule<AudioModule>())
            {
                audio->PlaySound("Clear.wav", 75.f);
            }

            state = EZoneState::Prep;
            timer = 0.f;
        }
        break;
    }

    case EZoneState::Prep: // Première pause de préparation après la fin de la zone
    {
        timer += _delta_time;

        if (timer >= prepDuration)
        {
            state = EZoneState::Barrage;
            timer = arcInterval;
            arcsFired = 0;
        }
        break;
    }

    case EZoneState::Barrage:
    {
        timer += _delta_time;

        if (timer >= arcInterval)
        {
            timer = 0.f;

            // Chaque arc est tiré sur un coin aléatoire
            const ECorner random_corner = static_cast<ECorner>(std::rand() % 4);
            FireArc(random_corner);

            arcsFired++;

            if (arcsFired >= arcCount)
            {
                state = EZoneState::PostPause;
                timer = 0.f;
            }
        }
        break;
    }

    case EZoneState::PostPause: // Première pause de préparation à la prochaine zone ou Boss
    {
        timer += _delta_time;

        if (timer >= postPauseDuration)
        {
            currentZone++;
            state = EZoneState::Playing;
            timer = 0.f;

            if (currentZone < 4)
            {
                gaugeRef->Reset();
            }
            else
            {
                SpawnBoss(); // la jauge n'est jamais reset mais reste invisible pour toujours...
            }
        }
        break;
    }
    }
}

void ZoneManager::FireArc(const ECorner _corner) const // Tire un arc de projectiles couvrant un quart de cercle depuis le coin donné
{
    GameObject* owner = GetOwner();
    if (!owner)
        return;

    Scene* scene = owner->GetScene();
    if (!scene)
        return;

    const WindowModule* window_module = Engine::GetInstance()->GetModuleManager()->GetModule<WindowModule>();
    const Maths::Vector2u window_size = window_module->GetSize();
    const float screen_width = static_cast<float>(window_size.x);
    const float screen_height = static_cast<float>(window_size.y);

    Maths::Vector2f corner_position;
    Maths::Vector2f direction_a;
    Maths::Vector2f direction_b;

    // Chaque coin définit sa position de départ
    switch (_corner)
    {
    case ECorner::TopLeft:
        corner_position = Maths::Vector2f(0.f, 0.f);
        direction_a = Maths::Vector2f(1.f, 0.f);
        direction_b = Maths::Vector2f(0.f, 1.f);
        break;
    case ECorner::TopRight:
        corner_position = Maths::Vector2f(screen_width, 0.f);
        direction_a = Maths::Vector2f(0.f, 1.f);
        direction_b = Maths::Vector2f(-1.f, 0.f);
        break;
    case ECorner::BottomRight:
        corner_position = Maths::Vector2f(screen_width, screen_height);
        direction_a = Maths::Vector2f(-1.f, 0.f);
        direction_b = Maths::Vector2f(0.f, -1.f);
        break;
    default: // BottomLeft
        corner_position = Maths::Vector2f(0.f, screen_height);
        direction_a = Maths::Vector2f(0.f, -1.f);
        direction_b = Maths::Vector2f(1.f, 0.f);
        break;
    }

    AssetsModule* assets = Engine::GetInstance()->GetModuleManager()->GetModule<AssetsModule>();
    Texture* bullet_texture = assets ? assets->LoadAsset<Texture>("Projectile.png") : nullptr;

    for (int i = 0; i < bulletsPerArc; ++i)
    {
        const float t = static_cast<float>(i) / static_cast<float>(bulletsPerArc - 1);

        Maths::Vector2f direction = Maths::Vector2f::Lerp(direction_a, direction_b, t);
        const float length = direction.Magnitude();

        if (length > 0.001f)
            direction = direction / length;

        if (GameObject* bullet = scene->CreateGameObject("EnemyBullet"))
        {
            bullet->SetPosition(corner_position);
            bullet->SetScale(Maths::Vector2f(0.65f, 0.65f));

            auto* b = bullet->CreateComponent<Bullet>();
            b->direction = direction;
            b->speed = arcBulletSpeed;
            b->isEnemy = true;
            b->rotationSpeed = 600.f;

            if (bullet_texture)
                bullet->CreateComponent<SpriteRenderer>(bullet_texture);

            auto* col = bullet->CreateComponent<SquareCollider>();
            col->SetWidth(10.f);
            col->SetHeight(10.f);
        }
    }
}
void ZoneManager::SpawnBoss() const
{
    GameObject* owner = GetOwner();
    if (!owner)
        return;

    Scene* scene = owner->GetScene();
    if (!scene)
        return;

    const WindowModule* window_module = Engine::GetInstance()->GetModuleManager()->GetModule<WindowModule>();
    const Maths::Vector2u window_size = window_module->GetSize();

    if (GameObject* boss = scene->CreateGameObject("Boss"))
    {
        boss->SetPosition(Maths::Vector2f(static_cast<float>(window_size.x) * 0.5f + 50.f, 150.f));
        boss->SetScale(Maths::Vector2f(4.f, 4.f));

        AssetsModule* assets = Engine::GetInstance()->GetModuleManager()->GetModule<AssetsModule>();
        if (assets)
        {
            Texture* boss_texture = assets->LoadAsset<Texture>("Boss.png");
            if (boss_texture)
                boss->CreateComponent<SpriteRenderer>(boss_texture);
        }

        auto* col = boss->CreateComponent<SquareCollider>();
        col->SetWidth(120.f);
        col->SetHeight(120.f);

        boss->CreateComponent<Boss>();
    }

    ModuleManager* module_manager = Engine::GetInstance()->GetModuleManager();

    if (AudioModule* audio = module_manager->GetModule<AudioModule>())
    {
        audio->PlayMusic("BossTheme.wav", 50.f, true);
    }

    if (WindowModule* window_module_mutable = module_manager->GetModule<WindowModule>())
    {
        window_module_mutable->TriggerShake(15.f, 0.4f);
    }
}