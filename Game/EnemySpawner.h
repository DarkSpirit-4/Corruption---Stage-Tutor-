#pragma once
#include "Core/Component.h"

class EnemySpawner final : public Component
{
public:
    void Update(float _delta_time) override;

    float spawnInterval = 10.f;
    float bossSpawnMultiplier = 2.5f; //  Multiplie spawnInterval pendant le combat de boss pour ralentir la vitesse de spawn des ennemis

private:
    float timer = 0.f;
};