#include "Player.h"

#include <cmath>

#include <SFML/Window/Keyboard.hpp>

#include "Core/GameObject.h"
#include "Components/SquareCollider.h"
#include "Modules/InputModule.h"
#include "Modules/WindowModule.h"
#include "Engine.h"
#include "ModuleManager.h"
#include "Health.h"

void Player::Update(const float _delta_time)
{
    GameObject* owner = GetOwner();
    Maths::Vector2f position = owner->GetPosition();

    // Cooldown du dash
    if (dashCooldownTimer > 0.f)
        dashCooldownTimer -= _delta_time;

    // Direction d'input actuelle (ZQSD)
    Maths::Vector2f input_direction(0.f, 0.f);

    if (InputModule::GetKey(sf::Keyboard::Key::D))
        input_direction.x += 1.f;
    if (InputModule::GetKey(sf::Keyboard::Key::Q))
        input_direction.x -= 1.f;
    if (InputModule::GetKey(sf::Keyboard::Key::Z))
        input_direction.y -= 1.f;
    if (InputModule::GetKey(sf::Keyboard::Key::S))
        input_direction.y += 1.f;

    const float input_length = input_direction.Magnitude();
    if (input_length > 0.1f)
    {
        input_direction = input_direction / input_length;
        lastMoveDirection = input_direction;
    }

    // Déclenchement du dash
    if (!isDashing && dashCooldownTimer <= 0.f && InputModule::GetKeyDown(sf::Keyboard::Key::Space))
    {
        isDashing = true;
        dashTimer = dashDuration;
        dashCooldownTimer = dashCooldown;
        dashDirection = (input_length > 0.1f) ? input_direction : lastMoveDirection;

        if (auto* health = owner->GetComponent<Health>())
        {
            health->TriggerInvincibility(dashDuration, false); // false = transparence fixe, pas de clignotement
        }
    }

    // Déplacement
    if (isDashing)
    {
        dashTimer -= _delta_time;

        position += dashDirection * dashSpeed * _delta_time;

        if (dashTimer <= 0.f)
        {
            isDashing = false;
        }
    }
    else
    {
        position += input_direction * speed * _delta_time;
    }

    // Limites de l'écran (taille réelle de la fenêtre)
    const WindowModule* window_module = Engine::GetInstance()->GetModuleManager()->GetModule<WindowModule>();
    const Maths::Vector2u window_size = window_module->GetSize();
    const float screen_width = static_cast<float>(window_size.x);
    const float screen_height = static_cast<float>(window_size.y);

    float half_w = 0.f;
    float half_h = 0.f;

    if (const auto* col = owner->GetComponent<SquareCollider>())
    {
        half_w = col->GetWidth() / 2.f;
        half_h = col->GetHeight() / 2.f;
    }

    if (position.x < half_w) position.x = half_w;
    if (position.x > screen_width - half_w) position.x = screen_width - half_w;
    if (position.y < half_h) position.y = half_h;
    if (position.y > screen_height - half_h) position.y = screen_height - half_h;

    owner->SetPosition(position);

    // Rotation vers la souris (toujours active, même pendant le dash)
    const Maths::Vector2f mouse_pos(
        static_cast<float>(InputModule::GetMousePosition().x),
        static_cast<float>(InputModule::GetMousePosition().y)
    );

    const Maths::Vector2f direction = mouse_pos - position;
    float angle = std::atan2(direction.y, direction.x) * 180.f / 3.14159265f;
    angle += 90.f;

    owner->SetRotation(sf::degrees(angle + 180.f));
}