#pragma once
#include "Core/Component.h"
#include "Maths/Vector2.h"

namespace BulletHell2 {

    class BH2_Asteroid : public Component
    {
    public:
        float speed = 350.f;
        void Update(float dt) override;
    };

} // namespace BulletHell2
