#include "CorruptionOrb.h"
#include "Bullet.h"

#include "Core/GameObject.h"
#include "Core/Scene.h"
#include "Components/SquareCollider.h"
#include "Components/SpriteRenderer.h"
#include "Assets/Texture.h"
#include "Modules/AssetsModule.h"
#include "Modules/AudioModule.h"
#include "Modules/WindowModule.h"
#include "Engine.h"
#include "ModuleManager.h"
#include "CorruptionGauge.h"

void CorruptionOrb::TakeDamage(const int _amount)
{
    if (currentHealth <= 0)
        return;

    currentHealth -= _amount;

    if (currentHealth <= 0)
    {
        currentHealth = 0;

        FireDeathBurst();

        ModuleManager* module_manager = Engine::GetInstance()->GetModuleManager();

        if (AudioModule* audio = module_manager->GetModule<AudioModule>())
        {
            audio->PlaySound("DeathHeart.wav", 50.f);
        }

        if (WindowModule* window_module = module_manager->GetModule<WindowModule>())
        {
            window_module->TriggerShake(8.f, 0.25f);
        }

        GameObject* owner = GetOwner();
        if (owner)
        {
            if (Scene* scene = owner->GetScene())
            {
                if (GameObject* game_manager = scene->FindGameObject("GameManager"))
                {
                    if (auto* gauge = game_manager->GetComponent<CorruptionGauge>())
                    {
                        gauge->Reduce(45.f);
                    }
                }
            }

            owner->MarkForDeletion();
        }
    }
}

void CorruptionOrb::FireDeathBurst() const // Tire une salve de projectiles tout autour de l'orbe
{
    const GameObject* owner = GetOwner();
    if (!owner)
        return;

    Scene* scene = owner->GetScene();
    if (!scene)
        return;

    const Maths::Vector2f position = owner->GetPosition();
    const float angle_step_rad = (2.f * 3.14159265f) / static_cast<float>(deathBurstBulletCount);
    Maths::Vector2f bullet_direction(1.f, 0.f);

    AssetsModule* assets = Engine::GetInstance()->GetModuleManager()->GetModule<AssetsModule>();
    Texture* bullet_texture = assets ? assets->LoadAsset<Texture>("HeartProjectile.png") : nullptr;

    for (int i = 0; i < deathBurstBulletCount; ++i)
    {
        if (GameObject* bullet = scene->CreateGameObject("EnemyBullet"))
        {
            bullet->SetPosition(position);
            bullet->SetScale(Maths::Vector2f(1.f, 1.f));

            auto* b = bullet->CreateComponent<Bullet>();
            b->direction = bullet_direction;
            b->speed = deathBurstBulletSpeed;
            b->isEnemy = true;

            if (bullet_texture)
                bullet->CreateComponent<SpriteRenderer>(bullet_texture);

            auto* col = bullet->CreateComponent<SquareCollider>();
            col->SetWidth(10.f);
            col->SetHeight(10.f);
        }

        bullet_direction = bullet_direction.Rotate(angle_step_rad);
    }
}