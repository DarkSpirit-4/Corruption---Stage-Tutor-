#pragma once
#include "Core/Component.h"

class Health;

class HealthUI final : public Component
{
public:
    void Render(sf::RenderWindow* _window) override;

    Health* healthRef = nullptr;

    float heartRadius = 12.f;
    float heartSpacing = 32.f;
    Maths::Vector2f origin = Maths::Vector2f(20.f, 20.f);
};