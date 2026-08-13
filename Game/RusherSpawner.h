#pragma once
#include "Core/Component.h"

class RusherSpawner final : public Component
{
public:
    void Update(float _delta_time) override;

    float spawnInterval = 11.f;

private:
    float timer = 0.f;
};