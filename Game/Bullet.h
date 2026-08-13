#pragma once
#include "Core/Component.h"
#include "Maths/Vector2.h"

class Bullet final : public Component
{
public:
    void Update(float _delta_time) override;

    Maths::Vector2f direction = Maths::Vector2f(0.f, -1.f);
    float speed = 800.f;
    bool isEnemy = false;

    float rotationSpeed = 0.f; // degrés par seconde, 0 = pas de rotation
};