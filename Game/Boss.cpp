#include "Boss.h"
#include "Bullet.h"
#include "CorruptionOrb.h"

#include <cmath>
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

bool Boss::HasBeenDefeated = false;

namespace
{
    float RandomFloat(const float _min, const float _max)
    {
        return _min + static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX) * (_max - _min);
    }
}

void Boss::Update(const float _delta_time)
{
    if (state == EBossState::Dead)
        return;

    if (state == EBossState::OrbPhase)
    {
        MoveToCenter(_delta_time);
        UpdateBlink(_delta_time);
        CheckOrbsCleared();
        return;
    }

    UpdateMovement(_delta_time);

    const float current_interval = (state == EBossState::Phase2Attacking) ? phase2FireInterval : phase1FireInterval;

    fireTimer += _delta_time;

    if (fireTimer >= current_interval)
    {
        fireTimer = 0.f;
        FireArc();
    }
}

void Boss::UpdateBlink(const float _delta_time) // Fait clignoter le sprite pour signaler visuellement l'invincibilité après la première phase
{
    blinkTimer += _delta_time;

    if (blinkTimer >= blinkInterval)
    {
        blinkTimer = 0.f;
        blinkVisible = !blinkVisible;
        ApplyVisibility(blinkVisible);
    }
}

void Boss::ApplyVisibility(const bool _visible) const
{
    const GameObject* owner = GetOwner();
    if (!owner)
        return;

    const unsigned char alpha = _visible ? 255 : 60;

    if (auto* sprite = const_cast<GameObject*>(owner)->GetComponent<SpriteRenderer>())
    {
        sprite->color.a = alpha;
    }
    else if (auto* rect = const_cast<GameObject*>(owner)->GetComponent<RectangleShapeRenderer>())
    {
        sf::Color c = sf::Color::White;
        c.a = alpha;
        rect->SetColor(c);
    }
}

void Boss::UpdateMovement(const float _delta_time) // Déplacement horizontale de gauche à droite entre les bords de l'écran
{
    GameObject* owner = GetOwner();
    if (!owner)
        return;

    const float speed = (state == EBossState::Phase2Attacking) ? phase2MoveSpeed : phase1MoveSpeed;

    Maths::Vector2f position = owner->GetPosition();

    const WindowModule* window_module = Engine::GetInstance()->GetModuleManager()->GetModule<WindowModule>();
    const Maths::Vector2u window_size = window_module->GetSize();
    const float screen_width = static_cast<float>(window_size.x);

    float half_width = 60.f;
    if (const auto* col = owner->GetComponent<SquareCollider>())
        half_width = col->GetWidth() * 0.5f;

    const float min_x = half_width;
    const float max_x = screen_width - half_width;

    position.x += moveDirectionX * speed * _delta_time;

    if (position.x <= min_x)
    {
        position.x = min_x;
        moveDirectionX = 1.f;
    }
    else if (position.x >= max_x)
    {
        position.x = max_x;
        moveDirectionX = -1.f;
    }

    owner->SetPosition(position);
}

void Boss::MoveToCenter(const float _delta_time) // Quand le Boss entre dans sa deuxième phase, il revient au centre
{
    GameObject* owner = GetOwner();
    if (!owner)
        return;

    const WindowModule* window_module = Engine::GetInstance()->GetModuleManager()->GetModule<WindowModule>();
    const Maths::Vector2u window_size = window_module->GetSize();
    const float center_x = static_cast<float>(window_size.x) * 0.5f;

    Maths::Vector2f position = owner->GetPosition();
    const float diff = center_x - position.x;

    if (std::abs(diff) < 2.f)
    {
        position.x = center_x;
        owner->SetPosition(position);
        return;
    }

    const float direction = (diff > 0.f) ? 1.f : -1.f;
    position.x += direction * returnToCenterSpeed * _delta_time;

    if ((direction > 0.f && position.x > center_x) || (direction < 0.f && position.x < center_x))
        position.x = center_x;

    owner->SetPosition(position);
}

void Boss::TakeDamage(const int _amount)
{
    if (IsInvincible() || IsDead())
        return;

    currentHealth -= _amount;

    if (currentHealth <= 0)
    {
        currentHealth = 0;
        state = EBossState::Dead;

        HasBeenDefeated = true;

        if (GameObject* owner = GetOwner())
            owner->MarkForDeletion();

        return;
    }

    if (state == EBossState::Phase1Attacking && currentHealth <= 50)
    {
        EnterOrbPhase();
    }
}

void Boss::EnterOrbPhase() // Déclenche la phase d'invincibilité et fait apparaître 3 orbes
{
    state = EBossState::OrbPhase;
    orbsSpawned = false;
    blinkTimer = 0.f;
    blinkVisible = true;
    SpawnOrbs();
}

void Boss::SpawnOrbs() // Apparition des orbes
{
    GameObject* owner = GetOwner();
    if (!owner)
        return;

    Scene* scene = owner->GetScene();
    if (!scene)
        return;

    const WindowModule* window_module = Engine::GetInstance()->GetModuleManager()->GetModule<WindowModule>();
    const Maths::Vector2u window_size = window_module->GetSize();

    constexpr float margin = 80.f;

    const float min_y = static_cast<float>(window_size.y) * 0.5f;
    const float max_y = static_cast<float>(window_size.y) - margin;

    AssetsModule* assets = Engine::GetInstance()->GetModuleManager()->GetModule<AssetsModule>();
    Texture* orb_texture = assets ? assets->LoadAsset<Texture>("Heart.png") : nullptr;

    for (int i = 0; i < orbsToSpawn; ++i)
    {
        const float x = RandomFloat(margin, static_cast<float>(window_size.x) - margin);
        const float y = RandomFloat(min_y, max_y);

        if (GameObject* orb = scene->CreateGameObject("BossOrb"))
        {
            orb->SetPosition(Maths::Vector2f(x, y));
            orb->SetScale(Maths::Vector2f(1.f, 1.f));

            if (orb_texture)
                orb->CreateComponent<SpriteRenderer>(orb_texture);

            auto* col = orb->CreateComponent<SquareCollider>();
            col->SetWidth(32.f);
            col->SetHeight(32.f);

            auto* orb_component = orb->CreateComponent<CorruptionOrb>();
            orb_component->maxHealth = 10;
            orb_component->currentHealth = 10;
        }
    }

    orbsSpawned = true;
}

void Boss::CheckOrbsCleared() // Vérifie si toutes les orbes de la phase d'invincibilité ont été détruites pour passer à la phase 2
{
    if (!orbsSpawned)
        return;

    GameObject* owner = GetOwner();
    if (!owner)
        return;

    Scene* scene = owner->GetScene();
    if (!scene)
        return;

    for (const auto& game_object : scene->GetGameObjects())
    {
        if (game_object && !game_object->IsMarkedForDeletion() && game_object->GetName() == "BossOrb")
        {
            return;
        }
    }

    state = EBossState::Phase2Attacking;
    fireTimer = 0.f;

    ApplyVisibility(true);

    if (WindowModule* window_module = Engine::GetInstance()->GetModuleManager()->GetModule<WindowModule>())
    {
        window_module->TriggerZoom(0.95f, 1.5f); // léger zoom pour la deuxième phase
    }
}

void Boss::FireArc() const // Tire un arc de projectiles en direction du joueur
{
    const GameObject* owner = GetOwner();
    if (!owner)
        return;

    Scene* scene = owner->GetScene();
    if (!scene)
        return;

    const Maths::Vector2f position = owner->GetPosition();

    Maths::Vector2f base_direction(0.f, 1.f);

    if (GameObject* player_object = scene->FindGameObject("Player"))
    {
        Maths::Vector2f to_player = player_object->GetPosition() - position;
        const float length = to_player.Magnitude();

        if (length > 0.1f)
            base_direction = to_player / length;
    }

    const float half_arc = arcAngleDegrees * 0.5f;
    const float step = (bulletsPerArc > 1)
        ? (arcAngleDegrees / static_cast<float>(bulletsPerArc - 1))
        : 0.f;

    AssetsModule* assets = Engine::GetInstance()->GetModuleManager()->GetModule<AssetsModule>();
    Texture* bullet_texture = assets ? assets->LoadAsset<Texture>("Projectile.png") : nullptr;

    for (int i = 0; i < bulletsPerArc; ++i)
    {
        const float angle_deg = -half_arc + step * static_cast<float>(i);
        const float angle_rad = angle_deg * 3.14159265f / 180.f;

        const Maths::Vector2f bullet_direction = base_direction.Rotate(angle_rad);

        if (GameObject* bullet = scene->CreateGameObject("EnemyBullet"))
        {
            bullet->SetPosition(position);
            bullet->SetScale(Maths::Vector2f(0.65f, 0.65f));

            auto* b = bullet->CreateComponent<Bullet>();
            b->direction = bullet_direction;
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