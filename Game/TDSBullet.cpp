#include "TDSBullet.h"
#include "TDSMap.h"
#include "Core/GameObject.h"
#include <SFML/Graphics.hpp>
#include <cmath>

namespace TopDown {

    void TDSBullet::Update(float dt)
    {
        if (done) return;

        Maths::Vector2f pos = GetOwner()->GetPosition();

        pos.x += direction.x * speed * dt;
        pos.y += direction.y * speed * dt;
        GetOwner()->SetPosition(pos);

        if (pos.x < 0.f || pos.x > MAP_LIMIT || pos.y < 0.f || pos.y > MAP_LIMIT)
        {
            done = true;
        }

        // Dans Update(), remplacer le bloc collision mur :
        if (!done && mapRef)
        {
            if (!mapRef->IsWalkable(pos.x, pos.y) && !mapRef->IsWater(pos.x, pos.y))
                done = true;
        }
    }

    void TDSBullet::Render(sf::RenderWindow* window)
    {
        if (done) return;

        Maths::Vector2f pos = GetOwner()->GetPosition();

        // Balle
        sf::CircleShape c(radius);
        c.setOrigin({ radius, radius });
        c.setPosition({ pos.x, pos.y });
        c.setFillColor(isEnemy ? sf::Color(255, 80, 40) : sf::Color(255, 240, 80));

        // Traînée
        sf::RectangleShape trail({ radius * 4.f, radius * 1.2f });
        trail.setOrigin({ radius * 4.f, radius * 0.6f });
        trail.setPosition({ pos.x, pos.y });
        float angleDeg = std::atan2(direction.y, direction.x) * 180.f / 3.14159f;
        trail.setRotation(sf::degrees(angleDeg));
        sf::Color trailColor = isEnemy ? sf::Color(255, 80, 40, 80) : sf::Color(255, 240, 80, 80);
        trail.setFillColor(trailColor);

        window->draw(trail);
        window->draw(c);
    }

    void TDSBullet::Present()
    {
        if (done)
        {
            GetOwner()->MarkForDeletion();
        }
    }

}