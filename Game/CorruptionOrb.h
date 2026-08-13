#pragma once
#include "Core/Component.h"

class CorruptionOrb final : public Component
{
public:
    void TakeDamage(int _amount);

    int maxHealth = 10;
    int currentHealth = 10;

    int deathBurstBulletCount = 32;
    float deathBurstBulletSpeed = 200.f;

private:
    void FireDeathBurst() const;
};