#include "Components/SpriteRenderer.h"
#include "Core/GameObject.h"

SpriteRenderer::SpriteRenderer(Texture* _texture)
{
    texture = _texture;

    const sf::Vector2u size = texture->GetTexture().getSize();

    rect = sf::IntRect({ 0, 0 }, { static_cast<int>(size.x), static_cast<int>(size.y) }); //Changé
}

void SpriteRenderer::Render(sf::RenderWindow* _window)
{
    ARenderedComponent::Render(_window);

    if (!texture) return;

    sf::Sprite sprite(texture->GetTexture());
    sprite.setTextureRect(rect);

    sprite.setColor(color); //Ajouté

    sf::Vector2f size = static_cast<sf::Vector2f>(texture->GetTexture().getSize());
    sprite.setOrigin(size * 0.5f); //Ajouté

    sprite.setPosition(static_cast<sf::Vector2f>(GetOwner()->GetPosition()));
    sprite.setRotation(GetOwner()->GetRotation());
    sprite.setScale(static_cast<sf::Vector2f>(GetOwner()->GetScale()));

    _window->draw(sprite);
}