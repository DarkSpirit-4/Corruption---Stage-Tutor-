#include "TDSBullet.h"
#include "TDSMap.h"
#include "Core/GameObject.h"
#include <SFML/Graphics.hpp>
#include "Assets/Texture.h"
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

        if (texture)
        {
            const sf::Texture& tex = texture->GetTexture();
            sf::Sprite sprite(tex);
            sprite.setOrigin({ tex.getSize().x / 2.f, tex.getSize().y / 2.f });
            sprite.setPosition({ pos.x, pos.y });
            float s = (radius * 2.f) / static_cast<float>(tex.getSize().x);
            sprite.setScale({ s, s });
            float angle = std::atan2(direction.y, direction.x) * 180.f / 3.14159f;
            sprite.setRotation(sf::degrees(angle));
            sprite.setColor(isEnemy ? sf::Color(255, 120, 120) : sf::Color::White);
            window->draw(sprite);
        }
        else
        {
            sf::CircleShape c(radius);
            c.setOrigin({ radius, radius });
            c.setPosition({ pos.x, pos.y });
            c.setFillColor(isEnemy ? sf::Color(255, 80, 80) : sf::Color(255, 255, 100));
            window->draw(c);
        }
    }

    void TDSBullet::Present()
    {
        if (done)
        {
            GetOwner()->MarkForDeletion();
        }
    }

}