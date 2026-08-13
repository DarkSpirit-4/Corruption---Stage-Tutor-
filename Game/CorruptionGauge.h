#pragma once
#include "Core/Component.h"

class CorruptionGauge final : public Component
{
public:
    void Update(float _delta_time) override;

    void Reduce(float _amount);
    void Reset();

    float GetValue() const { return value; }
    bool IsDepleted() const { return reachedZero; }

    float value = 100.f;
    float increasePerSecond = 0.5f;

private:
    bool reachedZero = false;
};