#pragma once
#include "Core/Component.h"
#include <SFML/Graphics.hpp>

class Texture;

namespace TowerDefense2 {
    class MapRenderer : public Component {
    public:
        void Awake() override;
        void Render(sf::RenderWindow* _window) override;

    private:
        Texture* m_grassTex = nullptr;
        Texture* m_pathTex = nullptr;
        Texture* m_baseTex = nullptr;
    };
}