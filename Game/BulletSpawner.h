#pragma once
#include "Core/Component.h"

class BulletSpawner final : public Component
{
public:
    void Update(float _delta_time) override;

    float spawnInterval = 0.5f;
    float bossSpawnMultiplier = 2.5f; //  Multiplie spawnInterval pendant le combat de boss pour ralentir la vitesse de spawn des balles

private:
    float timer = 0.f;
};