#pragma once
#include "Core/Component.h"
#include "Assets/Texture.h"
#include <SFML/Graphics.hpp>
#include <vector>

namespace Clicker {

    struct FloatingText
    {
        float     x, y;
        float     lifetime;
        long long value;
    };

    class ClickerComponent : public Component
    {
    public:
        Texture* targetTexture = nullptr;
        Texture* coinTexture = nullptr;
        float    radius = 90.f;

        void Start()                          override;
        void Update(float dt)                 override;
        void Render(sf::RenderWindow* window) override;

    private:
        bool  wasPressed = false;
        float pulseScale = 1.f;
        float pulseTimer = 0.f;
        float autoTimer = 0.f;
        float bonusSpawn = 0.f;
        float nextBonus = 30.f;

        std::vector<FloatingText> floatingTexts;

        void OnClick();
        void SpawnBonus();
        void DrawFloatingTexts(sf::RenderWindow* window, sf::Font& font);
    };
}