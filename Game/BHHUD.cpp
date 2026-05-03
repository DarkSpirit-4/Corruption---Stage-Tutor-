#include "BHHUD.h"
#include "BHGameState.h"
#include "InputModule.h"
#include "Engine.h"
#include "ModuleManager.h"
#include "Modules/SceneModule.h"
#include "MenuScene.h"
#include <SFML/Graphics.hpp>
#include <cmath>

namespace BulletHell {

    void BHHUD::Start()
    {
        static sf::Font sharedFont;
        static bool loaded = false;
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

    void BHHUD::Update(float dt)
    {
        auto& gs = BHGameState::Get();
        if ((gs.gameOver || gs.victory)
            && InputModule::GetMouseButtonDown(sf::Mouse::Button::Left))
        {
            Maths::Vector2i m = InputModule::GetMousePosition();
            if (sf::FloatRect({ 390.f, 420.f }, { 220.f, 50.f })
                .contains(sf::Vector2f(m.x, m.y)))
                Engine::GetInstance()->GetModuleManager()
                ->GetModule<SceneModule>()->SetScene<MenuScene>();
        }
    }

    void BHHUD::DrawText(sf::RenderWindow* w, const std::string& txt,
        float x, float y, unsigned sz, sf::Color col)
    {
        if (!fontLoaded) return;
        sf::Text shadow(*fontPtr, txt, sz);
        shadow.setFillColor(sf::Color(0, 0, 0, 160));
        shadow.setPosition({ x + 2.f, y + 2.f });
        w->draw(shadow);
        sf::Text t(*fontPtr, txt, sz);
        t.setFillColor(col);
        t.setPosition({ x, y });
        w->draw(t);
    }

    void BHHUD::DrawProgressBar(sf::RenderWindow* w,
        float x, float y, float bw, float bh, float ratio, sf::Color fill)
    {
        sf::RectangleShape bg({ bw, bh });
        bg.setPosition({ x, y });
        bg.setFillColor(sf::Color(40, 40, 40, 200));
        w->draw(bg);
        sf::RectangleShape bar({ bw * std::max(0.f, std::min(1.f, ratio)), bh });
        bar.setPosition({ x, y });
        bar.setFillColor(fill);
        w->draw(bar);
    }

    void BHHUD::Render(sf::RenderWindow* window)
    {
        if (!fontLoaded) return;
        auto& gs = BHGameState::Get();

        sf::RectangleShape bar(sf::Vector2f(1000.f, 44.f));
        bar.setFillColor(sf::Color(0, 0, 0, 170));
        window->draw(bar);

        DrawText(window, "Score: " + std::to_string(gs.score),
            10.f, 8.f, 22, sf::Color::White);

        DrawText(window, currentPhase, 340.f, 8.f, 20, sf::Color(180, 220, 255));

        float phaseRatio = gs.phaseTimer / 20.f;
        DrawProgressBar(window, 340.f, 34.f, 200.f, 6.f,
            phaseRatio, sf::Color(80, 180, 255));

        for (int i = 0; i < gs.lives; ++i)
        {
            sf::CircleShape heart(10.f);
            heart.setFillColor(sf::Color(220, 50, 50));
            heart.setOutlineColor(sf::Color(255, 120, 120));
            heart.setOutlineThickness(1.f);
            heart.setPosition({ 850.f + i * 30.f, 10.f });
            window->draw(heart);
        }

        if (gs.gameOver)
        {
            sf::RectangleShape overlay(sf::Vector2f(1000.f, 650.f));
            overlay.setFillColor(sf::Color(0, 0, 0, 170));
            window->draw(overlay);

            DrawText(window, "GAME OVER", 290.f, 210.f, 64, sf::Color::Red);
            DrawText(window, "Score final : " + std::to_string(gs.score),
                340.f, 300.f, 28, sf::Color::White);

            sf::RectangleShape btn({ 220.f, 50.f });
            btn.setPosition({ 390.f, 420.f });
            btn.setFillColor(sf::Color(60, 100, 180));
            btn.setOutlineColor(sf::Color::White);
            btn.setOutlineThickness(2.f);
            window->draw(btn);
            DrawText(window, "Retour au menu", 408.f, 432.f, 18, sf::Color::White);
            return;
        }

        if (gs.victory)
        {
            sf::RectangleShape overlay(sf::Vector2f(1000.f, 650.f));
            overlay.setFillColor(sf::Color(0, 0, 0, 150));
            window->draw(overlay);

            DrawText(window, "VICTOIRE !", 310.f, 210.f, 64, sf::Color::Yellow);
            DrawText(window, "Score final : " + std::to_string(gs.score),
                340.f, 300.f, 28, sf::Color::White);

            sf::RectangleShape btn({ 220.f, 50.f });
            btn.setPosition({ 390.f, 420.f });
            btn.setFillColor(sf::Color(60, 100, 180));
            btn.setOutlineColor(sf::Color::White);
            btn.setOutlineThickness(2.f);
            window->draw(btn);
            DrawText(window, "Retour au menu", 408.f, 432.f, 18, sf::Color::White);
        }
    }
}