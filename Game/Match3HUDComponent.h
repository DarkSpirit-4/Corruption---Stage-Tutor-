#pragma once
#include "Core/Component.h"
#include "Match3GameState.h"
#include <SFML/Graphics.hpp>
#include <string>

namespace Match3 {

    class Match3HUDComponent : public Component
    {
    public:
        float panelX = 0.f;
        float panelW = 185.f;
        float winH = 600.f;

        void Start()  override;
        void Render(sf::RenderWindow* window) override;

        void NotifyMatch(int gemsDestroyed);

    private:
        sf::Font* fontPtr = nullptr;
        bool      fontLoaded = false;

        float popupTimer = 0.f;
        int   lastGained = 0;

        void DrawText(sf::RenderWindow* window,
            const std::string& text,
            float x, float y,
            unsigned int size,
            sf::Color color);

        void DrawBar(sf::RenderWindow* window,
            float x, float y, float w, float h,
            float ratio, sf::Color fill, sf::Color bg);

        static std::string FormatScore(int n);
    };

}