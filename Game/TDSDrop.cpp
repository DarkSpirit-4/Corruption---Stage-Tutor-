#include "TDSDrop.h"
#include "Core/GameObject.h"
#include <cmath>
#include <SFML/Graphics.hpp>

namespace TopDown {

    void TDSDrop::Update(float dt)
    {
        if (collected) return;
        timer += dt;
        bobTimer += dt;
        if (timer >= lifetime)
            collected = true;
    }

    void TDSDrop::Render(sf::RenderWindow* window)
    {
        if (collected) return;

        Maths::Vector2f pos = GetOwner()->GetPosition();
        float bob = std::sin(bobTimer * 3.f) * 3.f;

        sf::Color col;
        std::string label;
        switch (dropType)
        {
        case DropType::Health:          col = sf::Color(220, 50, 50);  break;
        case DropType::Ammo:            col = sf::Color(50, 200, 220); break;
        case DropType::ScoreMultiplier: col = sf::Color(255, 215, 0);   break;
        case DropType::Shotgun:         col = sf::Color(180, 100, 40);  break;
        case DropType::MachineGun:      col = sf::Color(100, 100, 220); break;
        }

        // Clignotement dans les 2 dernières secondes
        if (lifetime - timer < 2.f && static_cast<int>(timer * 6) % 2 == 0)
            return;

        sf::CircleShape c(radius);
        c.setOrigin({ radius, radius });
        c.setPosition({ pos.x, pos.y + bob });
        c.setFillColor(col);
        c.setOutlineColor(sf::Color::White);
        c.setOutlineThickness(2.f);
        window->draw(c);

        // Icône selon type
        sf::RectangleShape icon({ 8.f, 8.f });
        icon.setOrigin({ 4.f, 4.f });
        icon.setPosition({ pos.x, pos.y + bob });
        icon.setFillColor(sf::Color::White);
        window->draw(icon);
    }

    void TDSDrop::Present()
    {
        if (collected)
            GetOwner()->MarkForDeletion();
    }

}