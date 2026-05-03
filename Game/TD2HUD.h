#pragma once
#include "Core/Component.h"
#include "TurretT.h"
#include <SFML/Graphics.hpp>
#include <string>

namespace TowerDefense2 {

    class TD2HUD : public Component
    {
    public:
        TD2HUD() = default;
        TD2HUD(const TD2HUD&) = delete;
        TD2HUD& operator=(const TD2HUD&) = delete;

        void Start()  override;
        void Render(sf::RenderWindow* window) override;

        void SetSelectedType(TurretType type, bool holding);

    private:
        sf::Font* m_fontPtr = nullptr;
        bool      m_fontLoaded = false;
        bool      m_holding = false;
        TurretType m_selected = TurretType::BASIC;

        void DrawText(sf::RenderWindow* w, const std::string& txt,
            float x, float y, unsigned sz, sf::Color col);
        void DrawHPBar(sf::RenderWindow* w, int hp, int maxHp,
            float x, float y, float width, float height);
    };

}
