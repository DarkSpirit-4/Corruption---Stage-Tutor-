#pragma once
#include "Core/Scene.h"

namespace TopDown {

    class TopDownScene : public Scene
    {
    public:
        TopDownScene();
        virtual ~TopDownScene() override = default;

        void Update(const float _delta_time);
    };

}