#pragma once
#include "Core/Component.h"
#include <SFML/Graphics.hpp>
#include <array>

namespace Clicker {

    class ClickerHUD : public Component
    {
    public:
        void Start()                          override;
        void Update(float dt)                 override;
        void Render(sf::RenderWindow* window) override;

    private:
        sf::Font* fontPtr = nullptr;
        bool      fontLoaded = false;

        struct ClickUpgrade { long long cost = 50LL; int level = 0; };
        ClickUpgrade clickUpgrade;

        struct Building {
            const char* name;
            const char* desc;
            long long   baseCost;
            int         owned = 0;
            long long CurrentCost() const {
                long long c = baseCost;
                for (int i = 0; i < owned; ++i) c = c * 115 / 100;
                return c;
            }
        };

        std::array<Building, 5> buildings = { {
            { "Curseur",   "+0.1/s",   15    },
            { "Mine",      "+0.5/s",   100   },
            { "Usine",     "+4/s",     500   },
            { "Labo",      "+20/s",    2000  },
            { "Vaisseau",  "+100/s",   10000 },
        } };

        void DrawText(sf::RenderWindow* w, const std::string& txt,
            float x, float y, unsigned sz, sf::Color col);
        void DrawProgressBar(sf::RenderWindow* w,
            float x, float y, float bw, float bh,
            float ratio, sf::Color fill);
        void DrawBuildingButton(sf::RenderWindow* w, const Building& b,
            float y, bool canAfford);
        void DrawVictoryScreen(sf::RenderWindow* w);
        void DrawBonusIndicator(sf::RenderWindow* w);
    };
}