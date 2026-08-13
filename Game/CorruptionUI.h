#pragma once
#include "Core/Component.h"

class CorruptionGauge;

class CorruptionUI final : public Component
{
public:
    void Render(sf::RenderWindow* _window) override;

    CorruptionGauge* gaugeRef = nullptr;

    float barWidth = 250.f;
    float barHeight = 30.f;
    float marginRight = 40.f;
    float marginTop = 30.f;
};