#pragma once
#include "Core/Component.h"
#include "Maths/Vector2.h"
#include <SFML/Graphics.hpp>

namespace TopDown {

    enum class DropType { Health, Ammo, ScoreMultiplier, Shotgun, MachineGun };

    class TDSDrop : public Component
    {
    public:
        DropType dropType = DropType::Health;
        float    lifetime = 8.f;   // disparaît après 8s

        void Update(float dt) override;
        void Render(sf::RenderWindow* window) override;
        void Present()        override;

        float radius = 12.f;
        bool  collected = false;

    private:
        float timer = 0.f;
        float bobTimer = 0.f;   // animation flottement
    };

}