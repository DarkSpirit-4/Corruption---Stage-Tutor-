#pragma once
#include "Core/Component.h"
#include <SFML/Graphics.hpp>

namespace Clicker {

    class ClickerComponent : public Component
    {
    public:
        void Update(float dt) override;
        void Render(sf::RenderWindow* window) override;

        void AddScore(long long amount);

        long long score = 0;
        int       pointsPerClick = 1;
        int       autoClickRate = 0;   // points/sec auto

        // Upgrades
        int  multiplierLevel = 0;  // coût : 50 * (level+1)
        int  autoClickerLevel = 0;  // coût : 100 * (level+1)

        float radius = 80.f;

    private:
        bool  wasPressed = false;
        float pulseScale = 1.f;
        float pulseTimer = 0.f;
    };

} // namespace Clicker