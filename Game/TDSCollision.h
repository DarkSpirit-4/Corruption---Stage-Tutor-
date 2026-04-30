#pragma once
#include "Core/Component.h"

namespace TopDown {
    class TDSCollision : public Component
    {
    public:
        void Update(float dt) override;
    };
}