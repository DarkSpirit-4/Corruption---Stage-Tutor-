#pragma once
#include "Core/Component.h"

class Health final : public Component
{
public:
    void Update(float _delta_time) override;

    void TakeDamage(int _amount);
    void Heal(int _amount);
    void TriggerInvincibility(float _duration, bool _blink = true);

    int maxHealth = 5;
    int currentHealth = 5;

    bool IsInvincible() const { return invincible; }
    bool IsDead() const { return currentHealth <= 0; }

private:
    bool invincible = false;
    float invincibleTimer = 0.f;
    float invincibilityDuration = 1.5f;

    bool blinkEnabled = true;
    float blinkTimer = 0.f;
    float blinkInterval = 0.1f;
    bool visible = true;

    void ApplyVisibility(bool _visible) const;
};