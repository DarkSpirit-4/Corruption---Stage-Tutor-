#pragma once
#include "Core/Component.h"
#include "Maths/Vector2.h"
#include <SFML/Graphics.hpp>
#include "Assets/Texture.h"

namespace TopDown {

    class TDSMap;

    class TDSBullet : public Component
    {
    public:
        using Component::Component;

        Texture* texture = nullptr;
        Maths::Vector2f direction;
        float           speed = 500.f;
        float           radius = 5.f;
        float           damage = 1.f;
        bool            isEnemy = false;
        TDSMap* mapRef = nullptr;

        void Update(float dt) override;
        void Render(sf::RenderWindow* window) override;
        void Present() override;

    private:
        bool  done = false;
        static constexpr float MAP_LIMIT = 30.f * 64.f;
    };

}