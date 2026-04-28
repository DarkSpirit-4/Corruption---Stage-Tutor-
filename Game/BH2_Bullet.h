#pragma once
#include "Core/Component.h"
#include "Maths/Vector2.h"

namespace BulletHell2 {

    class BH2_Bullet : public Component
    {
    public:
        Maths::Vector2f direction;
        float speed = 250.0f;
        bool isEnemy = false;

        void Update(float deltaTime) override;

    private:
        float lifetime = 0.0f;
        const float maxLifetime = 5.0f;
    };

} // namespace BulletHell2
