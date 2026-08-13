#pragma once
#include "Core/Component.h"

class LaserSpawner final : public Component
{
public:
    void Update(float _delta_time) override;

    float spawnInterval = 6.f;       // De la zone 2
    float zone3SpawnInterval = 3.f;  // De la zone 3, plus fréquent

private:
    float timer = 0.f;
};