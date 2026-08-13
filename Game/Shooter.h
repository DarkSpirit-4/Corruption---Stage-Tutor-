#pragma once
#include "Core/Component.h"

class Shooter final : public Component
{
public:
    void Update(float _delta_time) override;

    float fireRate = 0.25f;
    float timer = 0.f;
};