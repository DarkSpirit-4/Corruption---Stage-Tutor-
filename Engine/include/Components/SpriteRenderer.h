#pragma once

#include "Assets/Texture.h"
#include "Components/ARenderedComponent.h"
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/Color.hpp>

class SpriteRenderer : public ARenderedComponent
{
public:
    explicit SpriteRenderer(Texture* _texture);
    ~SpriteRenderer() override = default;

    void Render(sf::RenderWindow* _window) override;

    // Ajout de la variable color comme avant
    sf::Color color = sf::Color::White;

private:
    Texture* texture;
    // En SFML 3, sf::IntRect est un alias de sf::Rect<int>
    sf::IntRect rect;
};