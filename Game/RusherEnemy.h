#pragma once
#include "Core/Component.h"

class RusherEnemy final : public Component
{
public:
    void Update(float _delta_time) override;
    void TakeDamage(int _amount);

    int maxHealth = 8;
    int currentHealth = 8;
    float moveSpeed = 70.f;
};