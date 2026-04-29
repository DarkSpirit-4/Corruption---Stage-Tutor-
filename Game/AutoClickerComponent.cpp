#include "AutoClickerComponent.h"

namespace Clicker {

    void AutoClickerComponent::Update(float dt)
    {
        if (!clickerRef) return;
        if (clickerRef->autoClickRate <= 0) return;

        timer += dt;
        float interval = 1.f / static_cast<float>(clickerRef->autoClickRate);
        if (timer >= interval)
        {
            timer = 0.f;
            clickerRef->AddScore(clickerRef->pointsPerClick);
        }
    }

}