#pragma once
#include "Core/Component.h"
#include "Modules/InputModule.h"
#include "Core/GameObject.h"
#include "Components/SquareCollider.h"
#include "Engine.h"
#include <cmath>

namespace BulletHell2 {

    class BH2_Player : public Component
    {
    public:
        void Update(const float _delta_time) override
        {
            Maths::Vector2<float> position = GetOwner()->GetPosition();

            // MOUVEMENT ZQSD
            if (InputModule::GetKey(sf::Keyboard::Key::D))
                position.x += speed * _delta_time;
            if (InputModule::GetKey(sf::Keyboard::Key::Q))
                position.x -= speed * _delta_time;
            if (InputModule::GetKey(sf::Keyboard::Key::Z))
                position.y -= speed * _delta_time;
            if (InputModule::GetKey(sf::Keyboard::Key::S))
                position.y += speed * _delta_time;

            // LIMITES ECRAN
            const float screenWidth = 800.f;
            const float screenHeight = 800.f;
            float halfW = 0.f;
            float halfH = 0.f;
            auto* col = GetOwner()->GetComponent<SquareCollider>();
            if (col)
            {
                halfW = col->GetWidth() / 2.f;
                halfH = col->GetHeight() / 2.f;
            }
            if (position.x < halfW) position.x = halfW;
            if (position.x > screenWidth - halfW) position.x = screenWidth - halfW;
            if (position.y < halfH) position.y = halfH;
            if (position.y > screenHeight - halfH) position.y = screenHeight - halfH;

            GetOwner()->SetPosition(position);

            // ROTATION vers la souris
            Maths::Vector2f mousePos(
                static_cast<float>(InputModule::GetMousePosition().x),
                static_cast<float>(InputModule::GetMousePosition().y)
            );
            Maths::Vector2f direction = mousePos - position;
            float angle = std::atan2(direction.y, direction.x) * 180.f / 3.14159265f;
            angle += 90.f;
            GetOwner()->SetRotation(sf::degrees(angle + 180.f));
        }

        float speed = 200.0f;
    };

} // namespace BulletHell2
