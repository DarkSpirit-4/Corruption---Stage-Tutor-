#include "Laser.h"

#include <cmath>

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>

#include "Core/GameObject.h"
#include "Core/Scene.h"
#include "Health.h"
#include "Modules/AudioModule.h"
#include "Engine.h"
#include "ModuleManager.h"

void Laser::Update(const float _delta_time) // Le laser est divisé en deux : un pré - laser transparent(indicateur), puis un laser actif dangereux qui inflige des dégâts
{
    timer += _delta_time;

    if (phase == EPhase::Warning)
    {
        if (timer >= warningDuration)
        {
            phase = EPhase::Active;
            timer = 0.f;

            if (AudioModule* audio = Engine::GetInstance()->GetModuleManager()->GetModule<AudioModule>())
            {
                audio->PlaySound("Laser.wav", 50.f);
            }
        }
        return;
    }

    CheckPlayerCollision();

    if (timer >= activeDuration)
    {
        if (GameObject* owner = GetOwner())
            owner->MarkForDeletion();
    }
}

void Laser::CheckPlayerCollision()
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

    const Maths::Vector2f player_pos = player_object->GetPosition();

    bool colliding;
    if (orientation == ELaserOrientation::Horizontal)
        colliding = std::abs(player_pos.y - position) <= thickness * 0.5f;
    else
        colliding = std::abs(player_pos.x - position) <= thickness * 0.5f;

    if (!colliding)
        return;

    auto* health = player_object->GetComponent<Health>();

    if (health && !health->IsInvincible())
    {
        health->TakeDamage(1);
    }
}

void Laser::Render(sf::RenderWindow* _window)
{
    Component::Render(_window);

    if (!_window)
        return;

    const sf::Vector2u window_size = _window->getSize();
    constexpr float overshoot = 100.f; // un dépassement pour garantir une couverture totale des bords

    sf::Color color = (phase == EPhase::Warning)
        ? sf::Color(255, 255, 255, 80)
        : sf::Color(220, 20, 20, 230);

    sf::RectangleShape shape;

    if (orientation == ELaserOrientation::Horizontal)
    {
        shape.setSize(sf::Vector2f(static_cast<float>(window_size.x) + overshoot * 2.f, thickness));
        shape.setPosition({ -overshoot, position - thickness * 0.5f });
    }
    else
    {
        shape.setSize(sf::Vector2f(thickness, static_cast<float>(window_size.y) + overshoot * 2.f));
        shape.setPosition({ position - thickness * 0.5f, -overshoot });
    }

    shape.setFillColor(color);
    _window->draw(shape);
}