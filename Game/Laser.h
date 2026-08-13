#pragma once
#include "Core/Component.h"

enum class ELaserOrientation
{
    Horizontal,
    Vertical
};

class Laser final : public Component
{
public:
    void Update(float _delta_time) override;
    void Render(sf::RenderWindow* _window) override;

    ELaserOrientation orientation = ELaserOrientation::Horizontal;
    float position = 0.f; // Y si horizontal, X si vertical
    float thickness = 24.f;

    float warningDuration = 1.5f; // Durée du pré-laser
    float activeDuration = 2.f; // Durée du laser actif

private:
    enum class EPhase { Warning, Active };

    EPhase phase = EPhase::Warning;
    float timer = 0.f;

    void CheckPlayerCollision();
};