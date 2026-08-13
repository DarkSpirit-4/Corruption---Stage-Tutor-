#pragma once
#include "Core/Component.h"
#include "Maths/Vector2.h"

class Enemy final : public Component
{
public:
    void Update(float _delta_time) override;
    void TakeDamage(int _amount);

    int maxHealth = 5;
    int currentHealth = 5;

    Maths::Vector2f moveDirection = Maths::Vector2f(1.f, 0.f);
    float moveSpeed = 50.f;

    float fireRate = 3.f;
    int bulletsPerVolley = 8;
    float arcAngleDegrees = 50.f;

private:
    float fireTimer = 0.f;

    void FireVolley();
};