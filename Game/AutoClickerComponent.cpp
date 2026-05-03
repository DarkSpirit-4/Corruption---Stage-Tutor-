#include "AutoClickerComponent.h"
#include "ClickerGameState.h"

namespace Clicker {
    void AutoClickerComponent::Update(float dt)
    {
        auto& gs = ClickerGameState::Get();
        if (gs.perSecond <= 0.f) return;
        timer += dt;
        if (timer >= 1.f)
        {
            timer -= 1.f;
            gs.score += static_cast<long long>(gs.perSecond);
            gs.totalEarned += static_cast<long long>(gs.perSecond);
        }
    }
}