#pragma once
#include "Core/Component.h"
#include "Modules/InputModule.h"
#include "Maths/Vector2.h"

namespace BulletHell2 {

    class BH2_Shooter : public Component
    {
    public:
        void Update(float deltaTime) override;

        float fireRate = 0.23f;
        float timer = 0.0f;
    };

} // namespace BulletHell2
