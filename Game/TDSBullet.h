#pragma once
#include "Core/Component.h"
#include "Maths/Vector2.h"
#include <SFML/Graphics.hpp>

namespace TopDown {

    class TDSBullet : public Component
    {
    public:
        Maths::Vector2f direction = { 0.f, -1.f };
        float           speed = 700.f;
        bool            isEnemy = false;
        float           damage = 1.f;
        float           radius = 5.f;

        void Update(float dt) override;
        void Render(sf::RenderWindow* window) override;
        void Present()        override;

    private:
        bool done = false;
    };

}