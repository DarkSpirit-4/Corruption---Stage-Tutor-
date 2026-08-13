#include "Enemy.h"
#include "Bullet.h"

#include <cmath>

#include "Core/GameObject.h"
#include "Core/Scene.h"
#include "Components/SquareCollider.h"
#include "Components/SpriteRenderer.h"
#include "Assets/Texture.h"
#include "Modules/AssetsModule.h"
#include "Modules/WindowModule.h"
#include "Modules/AudioModule.h"
#include "Engine.h"
#include "ModuleManager.h"

void Enemy::Update(const float _delta_time)
{
    GameObject* owner = GetOwner();
    if (!owner)
        return;

    Maths::Vector2f position = owner->GetPosition();
    position += moveDirection * moveSpeed * _delta_time;
    owner->SetPosition(position);

    const WindowModule* window_module = Engine::GetInstance()->GetModuleManager()->GetModule<WindowModule>();
    const Maths::Vector2u window_size = window_module->GetSize();

    constexpr float margin = 60.f;

    if (position.x < -margin || position.x > static_cast<float>(window_size.x) + margin)
    {
        owner->MarkForDeletion();
        return;
    }

    fireTimer += _delta_time;

    if (fireTimer >= fireRate)
    {
        fireTimer = 0.f;
        FireVolley();
    }
}

void Enemy::TakeDamage(const int _amount) // Inflige des dégâts à l'ennemi et le supprime si ses PV tombent à 0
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

void Enemy::FireVolley() // Tire une salve de projectiles en arc sur la position du joueur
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

    const Maths::Vector2f position = owner->GetPosition();
    Maths::Vector2f base_direction = player_object->GetPosition() - position;

    const float length = base_direction.Magnitude();
    if (length > 0.1f)
        base_direction = base_direction / length;
    else
        base_direction = Maths::Vector2f(0.f, 1.f);

    const float half_arc = arcAngleDegrees * 0.5f;
    const float step = (bulletsPerVolley > 1)
        ? (arcAngleDegrees / static_cast<float>(bulletsPerVolley - 1))
        : 0.f;

    AssetsModule* assets = Engine::GetInstance()->GetModuleManager()->GetModule<AssetsModule>();
    Texture* bullet_texture = assets ? assets->LoadAsset<Texture>("EnemyProjectile.png") : nullptr;

    for (int i = 0; i < bulletsPerVolley; ++i)
    {
        const float angle_deg = -half_arc + step * static_cast<float>(i);
        const float angle_rad = angle_deg * 3.14159265f / 180.f;

        const Maths::Vector2f bullet_direction = base_direction.Rotate(angle_rad);

        if (GameObject* bullet = scene->CreateGameObject("EnemyBullet"))
        {
            bullet->SetPosition(position);
            bullet->SetScale(Maths::Vector2f(0.5f, 0.5));

            auto* b = bullet->CreateComponent<Bullet>();
            b->direction = bullet_direction;
            b->speed = 280.f;
            b->isEnemy = true;

            if (bullet_texture)
                bullet->CreateComponent<SpriteRenderer>(bullet_texture);

            auto* col = bullet->CreateComponent<SquareCollider>();
            col->SetWidth(10.f);
            col->SetHeight(10.f);
        }
    }
}