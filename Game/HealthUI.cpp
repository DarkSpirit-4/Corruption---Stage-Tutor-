#include "HealthUI.h"
#include "Health.h"

#include <SFML/Graphics/CircleShape.hpp>

void HealthUI::Render(sf::RenderWindow* _window)
{
    Component::Render(_window);

    if (!healthRef || !_window)
        return;

    sf::CircleShape heart(heartRadius);
    heart.setOrigin({ heartRadius, heartRadius });

    for (int i = 0; i < healthRef->maxHealth; ++i)
    {
        const float x = origin.x + heartRadius + static_cast<float>(i) * heartSpacing;
        const float y = origin.y + heartRadius;

        heart.setPosition({ x, y });

        if (i < healthRef->currentHealth)
        {
            heart.setFillColor(sf::Color::Cyan);
            heart.setOutlineThickness(0.f);
        }
        else
        {
            heart.setFillColor(sf::Color::Transparent);
            heart.setOutlineThickness(2.f);
            heart.setOutlineColor(sf::Color(120, 120, 120));
        }

        _window->draw(heart);
    }
}