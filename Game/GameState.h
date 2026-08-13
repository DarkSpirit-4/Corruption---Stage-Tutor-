#pragma once
#include "Core/Component.h"

class GameState final : public Component
{
public:
    void Update(float _delta_time) override;

private:
    bool triggered = false;
};