#include "HUDComponent.h"
#include "InputModule.h"
#include "Engine.h"
#include "ModuleManager.h"
#include "Modules/SceneModule.h"
#include "MenuScene.h"
#include <string>

namespace TowerDefence {

    void HUDComponent::Start()
    {
        static sf::Font sharedFont;
        static bool     loaded = false;
        if (!loaded)
        {
            const char* paths[] = {
                "C:/Windows/Fonts/arial.ttf",
                "C:/Windows/Fonts/segoeui.ttf",
                "C:/Windows/Fonts/tahoma.ttf", nullptr
            };
            for (int i = 0; paths[i]; ++i)
                if (sharedFont.openFromFile(paths[i])) { loaded = true; break; }
        }
        if (loaded) { fontPtr = &sharedFont; fontLoaded = true; }
    }

    void HUDComponent::Update(float dt)
    {
        auto& gs = GameState::Get();
        if ((gs.gameOver || gs.victory)
            && InputModule::GetMouseButtonDown(sf::Mouse::Button::Left))
        {
            Maths::Vector2i m = InputModule::GetMousePosition();
            if (sf::FloatRect({ 390.f, 290.f }, { 220.f, 50.f })
                .contains(sf::Vector2f(m.x, m.y)))
                Engine::GetInstance()->GetModuleManager()
                ->GetModule<SceneModule>()->SetScene<MenuScene>();
        }
    }

    void HUDComponent::DrawText(sf::RenderWindow* window,
        const std::string& text, float x, float y,
        unsigned int size, sf::Color color)
    {
        if (!fontLoaded) return;
        sf::Text shadow(*fontPtr, sf::String(text), size);
        shadow.setFillColor(sf::Color(0, 0, 0, 180));
        shadow.setPosition(sf::Vector2f(x + 2.f, y + 2.f));
        window->draw(shadow);
        sf::Text t(*fontPtr, sf::String(text), size);
        t.setFillColor(color);
        t.setPosition(sf::Vector2f(x, y));
        window->draw(t);
    }

    void HUDComponent::Render(sf::RenderWindow* window)
    {
        if (!fontLoaded) return;
        GameState& gs = GameState::Get();

        sf::RectangleShape banner(sf::Vector2f(1000.f, 44.f));
        banner.setFillColor(sf::Color(0, 0, 0, 170));
        banner.setPosition(sf::Vector2f(0.f, 0.f));
        window->draw(banner);

       
       DrawText(window, "HP: " + std::to_string(gs.playerHP),
            10.f, 8.f, 22,
            gs.playerHP > 5 ? sf::Color(220, 80, 80) : sf::Color::Red);

        DrawText(window, "$ " + std::to_string(gs.money),
            160.f, 8.f, 22, sf::Color(255, 215, 0));

        DrawText(window, "Vague " + std::to_string(gs.currentWave)
            + " / " + std::to_string(gs.maxWaves),
            360.f, 8.f, 22, sf::Color::White);

        DrawText(window, "Tour: " + std::to_string(towerCost) + "$",
            600.f, 8.f, 22,
            gs.money >= towerCost ? sf::Color(100, 255, 100)
            : sf::Color(200, 80, 80));

        DrawText(window, "[1] Rapide  [2] Normale  [3] Lourde",
            10.f, 620.f, 14, sf::Color(180, 180, 180));

        if (gs.gameOver)
        {
            sf::RectangleShape overlay(sf::Vector2f(1000.f, 650.f));
            overlay.setFillColor(sf::Color(0, 0, 0, 170));
            window->draw(overlay);
            DrawText(window, "GAME OVER", 295.f, 210.f, 60, sf::Color::Red);
            DrawText(window, "La base a ete detruite !",
                300.f, 285.f, 22, sf::Color(200, 200, 200));

            sf::RectangleShape btn({ 220.f, 50.f });
            btn.setPosition({ 390.f, 340.f });
            btn.setFillColor(sf::Color(60, 100, 180));
            btn.setOutlineColor(sf::Color::White);
            btn.setOutlineThickness(2.f);
            window->draw(btn);
            DrawText(window, "Retour au menu", 408.f, 352.f, 18, sf::Color::White);
            return;
        }

        if (gs.victory)
        {
            sf::RectangleShape overlay(sf::Vector2f(1000.f, 650.f));
            overlay.setFillColor(sf::Color(0, 0, 0, 150));
            window->draw(overlay);
            DrawText(window, "VICTOIRE !", 310.f, 210.f, 60, sf::Color::Yellow);
            DrawText(window, "Toutes les vagues repoussees !",
                260.f, 285.f, 22, sf::Color::White);
            DrawText(window, "Argent restant : $" + std::to_string(gs.money),
                330.f, 320.f, 20, sf::Color(255, 215, 0));

            sf::RectangleShape btn({ 220.f, 50.f });
            btn.setPosition({ 390.f, 370.f });
            btn.setFillColor(sf::Color(60, 100, 180));
            btn.setOutlineColor(sf::Color::White);
            btn.setOutlineThickness(2.f);
            window->draw(btn);
            DrawText(window, "Retour au menu", 408.f, 382.f, 18, sf::Color::White);
        }
    }
}