#include "GemComponent.h"
#include "Core/GameObject.h"
#include "Assets/Texture.h"

namespace Match3
{
    void GemComponent::Render(sf::RenderWindow* window)
    {
        GameObject* owner = GetOwner();
        if (!owner || !texture) return;

        sf::Vector2f pos(owner->GetPosition().x, owner->GetPosition().y);
        sf::Vector2f sz(owner->GetScale().x, owner->GetScale().y);

        const sf::Texture& tex = texture->GetTexture();
        sf::Vector2u        texSz = tex.getSize();

        float scaleX = sz.x / static_cast<float>(texSz.x);
        float scaleY = sz.y / static_cast<float>(texSz.y);

        // Ombre
        sf::RectangleShape shadow(sz);
        shadow.setPosition(sf::Vector2f(pos.x + 4.f, pos.y + 4.f));
        shadow.setFillColor(sf::Color(0, 0, 0, 60));
        window->draw(shadow);

        // Sprite
        sf::Sprite sprite(tex);
        sprite.setPosition(pos);
        sprite.setScale(sf::Vector2f(scaleX, scaleY));
        window->draw(sprite);

        // Indicateur de sélection
        if (isSelected)
        {
            sf::RectangleShape glow(sf::Vector2f(sz.x + 8.f, sz.y + 8.f));
            glow.setPosition(sf::Vector2f(pos.x - 4.f, pos.y - 4.f));
            glow.setFillColor(sf::Color::Transparent);
            glow.setOutlineColor(sf::Color(255, 240, 50, 230));
            glow.setOutlineThickness(4.f);
            window->draw(glow);

            sf::RectangleShape inner(sz);
            inner.setPosition(pos);
            inner.setFillColor(sf::Color(255, 255, 255, 30));
            inner.setOutlineColor(sf::Color(255, 255, 255, 180));
            inner.setOutlineThickness(2.f);
            window->draw(inner);
        }
    }
}