#pragma once
#include "Core/Component.h"
#include <SFML/Graphics.hpp>

namespace Clicker2 {
    class Clicker2Logic;

    struct UpgradeUI {
        sf::FloatRect rect;
        std::string   label;
    };

    class Clicker2HUD : public Component {
    public:
        void Awake() override;
        void Update(float _dt) override;
        void Render(sf::RenderWindow* _window) override;

    private:
        void DrawMoneyButton(sf::RenderWindow* w, const UpgradeUI& ui,
            bool canAfford, int price,
            const std::string& levelStr,
            const std::string& infoStr,
            bool isMaxed);
        void DrawGemButton(sf::RenderWindow* w, const UpgradeUI& ui,
            bool bought, bool canAfford, const std::string& desc);

        Clicker2Logic* m_logic = nullptr;
        sf::Font m_font;
        bool m_fontLoaded = false;

        UpgradeUI m_clickMultiplierBtn;
        UpgradeUI m_autoCoinBtn;
        UpgradeUI m_autoMultiplierBtn;

        // Boutons gemmes
        UpgradeUI m_gemLuckBtn;
        UpgradeUI m_gemClickBtn;
        UpgradeUI m_gemAutoBtn;
    };
}