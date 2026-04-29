#pragma once
#include "Core/Component.h"
#include "ClickerComponent.h"

namespace Clicker {

    class AutoClickerComponent : public Component
    {
    public:
        void Update(float dt) override;

        ClickerComponent* clickerRef = nullptr;
    private:
        float timer = 0.f;
    };

}