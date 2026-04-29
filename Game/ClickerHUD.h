#pragma once
#include "Core/Component.h"
#include <SFML/Graphics.hpp>

namespace Clicker {

    class ClickerComponent;

    class ClickerHUD : public Component {

    public:

        ClickerHUD() = default;
        ClickerHUD(const ClickerHUD&) = delete;
        ClickerHUD& operator=(const ClickerHUD&) = delete;

        void Start()  override;
        void Render(sf::RenderWindow* window) override;
        void Update(float dt) override;

    private:

        sf::Font* fontPtr = nullptr;
        bool              fontLoaded = false;
        ClickerComponent* clicker = nullptr;

        struct UpgradeBtn {
            sf::Vector2f position;
            sf::Vector2f size;
            std::string  label;
            int          cost;
            int          type;
        };

        UpgradeBtn upgrades[2];

        void DrawText(sf::RenderWindow* w, const std::string& txt,
            float x, float y, unsigned sz, sf::Color col);

        void DrawButton(sf::RenderWindow* w, const UpgradeBtn& btn, bool canAfford);
    };

}