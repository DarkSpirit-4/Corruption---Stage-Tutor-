#include "RusherEnemy.h"

#include <cmath>

#include "Core/GameObject.h"
#include "Core/Scene.h"
#include "Components/SquareCollider.h"
#include "Modules/AudioModule.h"
#include "Engine.h"
#include "ModuleManager.h"
#include "Health.h"

void RusherEnemy::Update(const float _delta_time)
{
    GameObject* owner = GetOwner();
    if (!owner)
        return;

    Scene* scene = owner->GetScene();
    if (!scene)
        return;

    GameObject* player_object = scene->FindGameObject("Player");
    if (!player_object)
        return;

    Maths::Vector2f position = owner->GetPosition();
    Maths::Vector2f direction = player_object->GetPosition() - position;

    const float length = direction.Magnitude();
    if (length > 0.1f)
    {
        direction = direction / length;
        position += direction * moveSpeed * _delta_time;
        owner->SetPosition(position);

        // Orientation de l'ennemi : Haut du sprite "La tête" pointé vers le joueur
        float angle = std::atan2(direction.y, direction.x) * 180.f / 3.14159265f;
        angle += 90.f;
        owner->SetRotation(sf::degrees(angle));
    }

    auto* rusher_collider = owner->GetComponent<SquareCollider>();
    auto* player_collider = player_object->GetComponent<SquareCollider>();

    if (rusher_collider && player_collider &&
        SquareCollider::IsColliding(*rusher_collider, *player_collider))
    {
        auto* health = player_object->GetComponent<Health>();

        // Ne cause de dégâts si le joueur est invincible mais le Rusher se supprime toujours au contact
        if (health && !health->IsInvincible())
        {
            health->TakeDamage(1);
        }

        owner->MarkForDeletion();
    }
}

void RusherEnemy::TakeDamage(const int _amount) // Inflige des dégâts au Rusher et le supprime si ses PV tombent à 0
{
    if (currentHealth <= 0)
        return;

    currentHealth -= _amount;

    if (currentHealth <= 0)
    {
        currentHealth = 0;

        if (AudioModule* audio = Engine::GetInstance()->GetModuleManager()->GetModule<AudioModule>())
        {
            audio->PlaySound("DeathEnemy.wav", 50.f);
        }

        if (GameObject* owner = GetOwner())
            owner->MarkForDeletion();
    }
}