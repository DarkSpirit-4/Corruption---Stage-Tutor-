#pragma once
#include "Core/Scene.h"
#include <SFML/Graphics.hpp>

namespace TopDown {
    class TopDownScene : public Scene {
    public:
        TopDownScene();
        void Update(const float _delta_time) const override;
        void Render(sf::RenderWindow* _window) const override;
    private:
        mutable sf::View m_camera;
    };
}