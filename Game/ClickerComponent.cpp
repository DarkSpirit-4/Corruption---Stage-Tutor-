#include "ClickerComponent.h"
#include "Core/GameObject.h"
#include "InputModule.h"
#include <cmath>

namespace Clicker {

    void ClickerComponent::AddScore(long long amount)
    {
        score += amount;
    }

    void ClickerComponent::Update(float dt)
    {
        // Pulse animation
        if (pulseTimer > 0.f)
        {
            pulseTimer -= dt * 4.f;
            pulseScale = 1.f + 0.12f * std::max(0.f, pulseTimer);
        }
        else pulseScale = 1.f;

        // Détection du clic sur le cercle
        Maths::Vector2i mouse = InputModule::GetMousePosition();
        Maths::Vector2f pos = GetOwner()->GetPosition();
        float dx = mouse.x - pos.x;
        float dy = mouse.y - pos.y;
        bool inCircle = std::sqrt(dx * dx + dy * dy) <= radius;
        bool pressed = InputModule::GetMouseButtonDown(sf::Mouse::Button::Left);

        if (pressed && inCircle && !wasPressed)
        {
            AddScore(pointsPerClick);
            pulseTimer = 1.f;
        }
        wasPressed = InputModule::GetMouseButton(sf::Mouse::Button::Left);
    }

    void ClickerComponent::Render(sf::RenderWindow* window)
    {
        Maths::Vector2f pos = GetOwner()->GetPosition();
        float r = radius * pulseScale;

        // Halo extérieur
        sf::CircleShape halo(r + 15.f);
        halo.setOrigin({ r + 15.f, r + 15.f });
        halo.setPosition({ pos.x, pos.y });
        halo.setFillColor(sf::Color(255, 180, 0, 60));
        window->draw(halo);

        // Corps principal
        sf::CircleShape body(r);
        body.setOrigin({ r, r });
        body.setPosition({ pos.x, pos.y });
        body.setFillColor(sf::Color(220, 140, 20));
        body.setOutlineColor(sf::Color(255, 220, 80));
        body.setOutlineThickness(4.f);
        window->draw(body);

        // Reflet
        sf::CircleShape shine(r * 0.3f);
        shine.setOrigin({ r * 0.3f, r * 0.3f });
        shine.setPosition({ pos.x - r * 0.25f, pos.y - r * 0.25f });
        shine.setFillColor(sf::Color(255, 255, 255, 80));
        window->draw(shine);
    }

} // namespace Clicker