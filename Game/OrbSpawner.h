#pragma once
#include "Core/Component.h"

class OrbSpawner final : public Component
{
public:
    void Update(float _delta_time) override;

    float spawnInterval = 15.f;

private:
    float timer = 0.f;
};