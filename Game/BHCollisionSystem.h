#pragma once
#include "Core/Component.h"

namespace BulletHell {

    class BHCollisionSystem : public Component
    {
    public:
        void Update(float dt) override;
    };

}