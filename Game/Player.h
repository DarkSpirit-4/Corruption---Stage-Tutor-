#pragma once
#include "Core/Component.h"
#include "Maths/Vector2.h"

class Player final : public Component
{
public:
    void Update(float _delta_time) override;

    float speed = 300.0f;

    float dashSpeed = 1000.f;
    float dashDuration = 0.20f;
    float dashCooldown = 2.f;

private:
    bool isDashing = false;
    float dashTimer = 0.f;
    float dashCooldownTimer = 0.f;
    Maths::Vector2f dashDirection = Maths::Vector2f(0.f, -1.f);
    Maths::Vector2f lastMoveDirection = Maths::Vector2f(0.f, -1.f);
};