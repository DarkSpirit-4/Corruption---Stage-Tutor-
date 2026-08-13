#include "Bullet.h"

#include "Core/GameObject.h"
#include "Core/Scene.h"
#include "Components/SquareCollider.h"
#include "Modules/WindowModule.h"
#include "Engine.h"
#include "ModuleManager.h"
#include "Health.h"
#include "CorruptionOrb.h"
#include "Enemy.h"
#include "Boss.h"
#include "RusherEnemy.h"

void Bullet::Update(const float _delta_time) // Projectile générique utilisé par le joueur et tous les ennemis / dangers du jeu
{
    GameObject* owner = GetOwner();
    if (!owner)
        return;

    Maths::Vector2f position = owner->GetPosition();
    position += direction * speed * _delta_time;
    owner->SetPosition(position);

    if (rotationSpeed != 0.f)
    {
        const sf::Angle current_rotation = owner->GetRotation();
        owner->SetRotation(current_rotation + sf::degrees(rotationSpeed * _delta_time));
    }

    const WindowModule* window_module = Engine::GetInstance()->GetModuleManager()->GetModule<WindowModule>();
    const Maths::Vector2u window_size = window_module->GetSize();

    constexpr float margin = 32.f;

    if (position.x < -margin || position.x > static_cast<float>(window_size.x) + margin ||
        position.y < -margin || position.y > static_cast<float>(window_size.y) + margin)
    {
        owner->MarkForDeletion();
        return;
    }

    Scene* scene = owner->GetScene();
    if (!scene)
        return;

    auto* bullet_collider = owner->GetComponent<SquareCollider>();
    if (!bullet_collider)
        return;

    if (isEnemy)
    {
        // La balle ennemie ne peut toucher que le joueur
        GameObject* player_object = scene->FindGameObject("Player");
        if (!player_object)
            return;

        auto* player_collider = player_object->GetComponent<SquareCollider>();

        if (player_collider && SquareCollider::IsColliding(*bullet_collider, *player_collider))
        {
            auto* health = player_object->GetComponent<Health>();

            // Quand il y a invincibilité, la balle traverse sans dégât ni suppression
            if (health && health->IsInvincible())
                return;

            if (health)
                health->TakeDamage(1);

            owner->MarkForDeletion();
        }
    }
    else
    {
        for (const auto& game_object : scene->GetGameObjects())
        {
            GameObject* target = game_object.get();

            if (!target || target->IsMarkedForDeletion())
                continue;

            auto* target_collider = target->GetComponent<SquareCollider>();
            if (!target_collider)
                continue;

            if (!SquareCollider::IsColliding(*bullet_collider, *target_collider))
                continue;

            if (auto* orb = target->GetComponent<CorruptionOrb>())
            {
                orb->TakeDamage(1);
                owner->MarkForDeletion();
                return;
            }

            if (auto* enemy = target->GetComponent<Enemy>())
            {
                enemy->TakeDamage(1);
                owner->MarkForDeletion();
                return;
            }

            if (auto* boss = target->GetComponent<Boss>())
            {
                boss->TakeDamage(1);
                owner->MarkForDeletion();
                return;
            }

            if (auto* rusher = target->GetComponent<RusherEnemy>())
            {
                rusher->TakeDamage(1);
                owner->MarkForDeletion();
                return;
            }
        }
    }
}