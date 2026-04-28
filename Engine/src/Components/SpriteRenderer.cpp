#include "Components/SpriteRenderer.h"
#include "Core/GameObject.h"

SpriteRenderer::SpriteRenderer(Texture* _texture)
{
    texture = _texture;

    const sf::Vector2u size = texture->GetTexture().getSize();

    // SFML 3 : Le constructeur prend deux sf::Vector2 (position et size)
    // On convertit les unsigned en int pour le Rect
    rect = sf::IntRect({ 0, 0 }, { static_cast<int>(size.x), static_cast<int>(size.y) });
}

void SpriteRenderer::Render(sf::RenderWindow* _window)
{
    ARenderedComponent::Render(_window);

    if (!texture) return;

    sf::Sprite sprite(texture->GetTexture());
    sprite.setTextureRect(rect);

    // --- LOGIQUE D'AVANT REPRISE ---

    // 2. Couleur
    sprite.setColor(color);

    // 3. ORIGINE (Le centre)
    // On utilise la taille de la texture comme dans ton ancien moteur
    sf::Vector2f size = static_cast<sf::Vector2f>(texture->GetTexture().getSize());
    sprite.setOrigin(size * 0.5f);

    // 4. Transformations (Position, Rotation, Scale)
    sprite.setPosition(static_cast<sf::Vector2f>(GetOwner()->GetPosition()));
    sprite.setRotation(GetOwner()->GetRotation());
    sprite.setScale(static_cast<sf::Vector2f>(GetOwner()->GetScale()));

    _window->draw(sprite);
}