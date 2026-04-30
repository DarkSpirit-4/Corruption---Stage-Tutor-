#include "TDSBullet.h"
#include "Core/GameObject.h"
#include <SFML/Graphics.hpp>

namespace TopDown {

    void TDSBullet::Update(float dt)
    {
        if (done) return;
        Maths::Vector2f pos = GetOwner()->GetPosition();
        pos.x += direction.x * speed * dt;
        pos.y += direction.y * speed * dt;
        GetOwner()->SetPosition(pos);

        if (pos.x < -50.f || pos.x > 1050.f || pos.y < -50.f || pos.y > 650.f)
            done = true;
    }

    void TDSBullet::Render(sf::RenderWindow* window)
    {
        if (done) return;
        Maths::Vector2f pos = GetOwner()->GetPosition();

        sf::CircleShape c(radius);
        c.setOrigin({ radius, radius });
        c.setPosition({ pos.x, pos.y });
        c.setFillColor(isEnemy ? sf::Color(255, 80, 40) : sf::Color(255, 240, 80));

        // Traînée lumineuse
        sf::RectangleShape trail({ radius * 3.f, radius * 1.2f });
        trail.setOrigin({ radius * 3.f, radius * 0.6f });
        trail.setPosition({ pos.x - direction.x * radius * 2.f,
                            pos.y - direction.y * radius * 2.f });
        float angle = std::atan2(direction.y, direction.x) * 180.f / 3.14159f;
        trail.setRotation(sf::degrees(angle));
        sf::Color trailColor = isEnemy ? sf::Color(255, 80, 40, 100) : sf::Color(255, 240, 80, 100);
        trail.setFillColor(trailColor);
        window->draw(trail);
        window->draw(c);
    }

    void TDSBullet::Present()
    {
        if (done) GetOwner()->MarkForDeletion();
    }

}