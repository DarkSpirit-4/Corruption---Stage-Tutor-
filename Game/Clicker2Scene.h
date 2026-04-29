#pragma once
#include "Core/Scene.h"

namespace Clicker2 {

    class Clicker2Scene final : public Scene
    {
    public:
        Clicker2Scene();
        virtual ~Clicker2Scene() override = default;

        void Update(const float _delta_time);

    private:
        void InitScene();
        bool m_isInitialized = false;
    };

}