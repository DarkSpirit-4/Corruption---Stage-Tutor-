#pragma once
#include "Core/Component.h"
#include <SFML/Graphics/Color.hpp>

class Texture;

class Background final : public Component
{
public:
    void Start() override;
    void Update(float _delta_time) override;
    void Render(sf::RenderWindow* _window) override;

    Texture* texture = nullptr;
    float scrollSpeed = 250.f;

    sf::Color tint = sf::Color::White; // White veut dire qu'il n'y a aucune teinte

private:
    float offsetY = 0.f;
};