#pragma once
#include "Core/Component.h"
#include <SFML/Graphics.hpp>
#include <string>

namespace BulletHell {

    class BHHUD : public Component
    {
    public:
        BHHUD() = default;
        BHHUD(const BHHUD&) = delete;
        BHHUD& operator=(const BHHUD&) = delete;

        void Start()  override;
        void Update(float dt) override;
        void Render(sf::RenderWindow* window) override;

        // Injecté depuis BulletHell2Scene pour afficher la phase
        std::string currentPhase = "Phase 1";

    private:
        sf::Font* fontPtr = nullptr;
        bool      fontLoaded = false;

        void DrawText(sf::RenderWindow* w, const std::string& txt,
            float x, float y, unsigned sz, sf::Color col);
        void DrawProgressBar(sf::RenderWindow* w,
            float x, float y, float bw, float bh,
            float ratio, sf::Color fill);
    };
}