#include "Match3HUDComponent.h"
#include "InputModule.h"
#include "Engine.h"
#include "SceneModule.h"
#include "ModuleManager.h"
#include "MenuScene.h"
#include <sstream>
#include <iomanip>

namespace Match3 {

    std::string Match3HUDComponent::FormatScore(int n)
    {
        if (n >= 1000000) return std::to_string(n / 1000000) + "M";
        if (n >= 1000)    return std::to_string(n / 1000) + "k";
        return std::to_string(n);
    }

    void Match3HUDComponent::NotifyMatch(int gemsDestroyed)
    {
        lastGained = Match3GameState::Get().PointsPerGem() * gemsDestroyed;
        popupTimer = 1.5f;
    }

    void Match3HUDComponent::Start()
    {
        static sf::Font sharedFont;
        static bool     loaded = false;
        if (!loaded)
        {
            const char* paths[] = {
                "C:/Windows/Fonts/arial.ttf",
                "C:/Windows/Fonts/segoeui.ttf",
                "C:/Windows/Fonts/tahoma.ttf",
                nullptr
            };
            for (int i = 0; paths[i]; ++i)
                if (sharedFont.openFromFile(paths[i])) { loaded = true; break; }
        }
        if (loaded) { fontPtr = &sharedFont; fontLoaded = true; }
    }

    void Match3HUDComponent::DrawText(sf::RenderWindow* window,
        const std::string& text,
        float x, float y,
        unsigned int size, sf::Color color)
    {
        if (!fontLoaded) return;
        sf::Text shadow(*fontPtr, sf::String(text), size);
        shadow.setFillColor(sf::Color(0, 0, 0, 160));
        shadow.setPosition(sf::Vector2f(x + 2.f, y + 2.f));
        window->draw(shadow);
        sf::Text t(*fontPtr, sf::String(text), size);
        t.setFillColor(color);
        t.setPosition(sf::Vector2f(x, y));
        window->draw(t);
    }

    void Match3HUDComponent::DrawBar(sf::RenderWindow* window,
        float x, float y, float w, float h,
        float ratio, sf::Color fill, sf::Color bg)
    {
        sf::RectangleShape bgr(sf::Vector2f(w, h));
        bgr.setPosition(sf::Vector2f(x, y));
        bgr.setFillColor(bg);
        bgr.setOutlineColor(sf::Color(80, 80, 80));
        bgr.setOutlineThickness(1.f);
        window->draw(bgr);

        float filled = w * (ratio < 0.f ? 0.f : ratio > 1.f ? 1.f : ratio);
        if (filled > 0.f)
        {
            sf::RectangleShape bar(sf::Vector2f(filled, h));
            bar.setPosition(sf::Vector2f(x, y));
            bar.setFillColor(fill);
            window->draw(bar);
        }
    }

    void Match3HUDComponent::Render(sf::RenderWindow* window)
    {
        Match3GameState& gs = Match3GameState::Get();

        if (popupTimer > 0.f) popupTimer -= 0.016f;

        // Fond panneau
        sf::RectangleShape panel(sf::Vector2f(panelW, winH));
        panel.setPosition(sf::Vector2f(panelX, 0.f));
        panel.setFillColor(sf::Color(15, 15, 30, 230));
        panel.setOutlineColor(sf::Color(60, 60, 100));
        panel.setOutlineThickness(2.f);
        window->draw(panel);

        float lx = panelX + 12.f;
        float cy = 18.f;

        DrawText(window, "MATCH 3", lx, cy, 22, sf::Color(120, 200, 255));
        cy += 40.f;

        // Séparateur
        sf::RectangleShape sep(sf::Vector2f(panelW - 24.f, 1.f));
        sep.setPosition(sf::Vector2f(lx, cy));
        sep.setFillColor(sf::Color(80, 80, 120));
        window->draw(sep);
        cy += 10.f;

        // Score
        DrawText(window, "SCORE", lx, cy, 13, sf::Color(160, 160, 200));
        cy += 20.f;
        DrawText(window, FormatScore(gs.score), lx, cy, 28, sf::Color(255, 215, 0));
        cy += 38.f;

        // Niveau
        DrawText(window, "NIVEAU  " + std::to_string(gs.level), lx, cy, 16, sf::Color(200, 200, 255));
        cy += 22.f;
        int matchNext = gs.level * 10;
        int matchPrev = (gs.level - 1) * 10;
        float prog = (gs.matchCount - matchPrev) / float(matchNext - matchPrev);
        DrawBar(window, lx, cy, panelW - 24.f, 10.f, prog,
            sf::Color(80, 160, 255), sf::Color(30, 30, 60));
        cy += 20.f;

        // Combo
        if (gs.combo > 0)
        {
            sf::Color cc = gs.combo >= 3 ? sf::Color(255, 100, 50)
                : gs.combo == 2 ? sf::Color(255, 180, 50)
                : sf::Color(200, 255, 100);
            DrawText(window, "COMBO x" + std::to_string(gs.combo) + "!", lx, cy, 18, cc);
        }
        cy += 28.f;

        // Séparateur
        sep.setPosition(sf::Vector2f(lx, cy));
        window->draw(sep);
        cy += 12.f;

        // Timer
        DrawText(window, "TEMPS", lx, cy, 13, sf::Color(160, 160, 200));
        cy += 20.f;
        int secs = static_cast<int>(gs.timeLeft);
        std::ostringstream oss;
        oss << secs / 60 << ":" << std::setfill('0') << std::setw(2) << secs % 60;
        sf::Color timerColor = gs.timeLeft > 30.f ? sf::Color(100, 230, 100)
            : gs.timeLeft > 10.f ? sf::Color(255, 180, 0)
            : sf::Color(255, 60, 60);
        DrawText(window, oss.str(), lx, cy, 26, timerColor);
        cy += 34.f;

        sf::Color timerFill = gs.timeLeft > 30.f ? sf::Color(60, 200, 60)
            : gs.timeLeft > 10.f ? sf::Color(220, 160, 0)
            : sf::Color(220, 40, 40);
        DrawBar(window, lx, cy, panelW - 24.f, 12.f,
            gs.timeLeft / 120.f, timerFill, sf::Color(40, 20, 20));
        cy += 24.f;

        // Stats
        cy += 8.f;
        DrawText(window, "Matches: " + std::to_string(gs.matchCount),
            lx, cy, 13, sf::Color(140, 140, 180));
        cy += 20.f;
        DrawText(window, "+/gemme: " + std::to_string(gs.PointsPerGem()),
            lx, cy, 13, sf::Color(140, 200, 140));

        // Popup score
        if (popupTimer > 0.f && lastGained > 0)
        {
            uint8_t alpha = static_cast<uint8_t>(200.f * popupTimer / 1.5f);
            DrawText(window, "+" + std::to_string(lastGained),
                lx + 20.f, 300.f, 22, sf::Color(255, 255, 100, alpha));
        }

        // Game Over overlay
        if (gs.gameOver)
        {
            sf::RectangleShape overlay(sf::Vector2f(1000.f, winH));
            overlay.setFillColor(sf::Color(0, 0, 0, 160));
            window->draw(overlay);
            DrawText(window, "TEMPS ECOULE !", 280.f, 220.f, 42, sf::Color(255, 60, 60));
            DrawText(window, "Score : " + FormatScore(gs.score), 320.f, 290.f, 26, sf::Color(255, 215, 0));
            DrawText(window, "Cliquez pour revenir au menu", 270.f, 350.f, 18, sf::Color(200, 200, 255));

            if (InputModule::GetMouseButtonDown(sf::Mouse::Button::Left))
                Engine::GetInstance()->GetModuleManager()
                ->GetModule<SceneModule>()->SetScene<MenuScene>();
        }
    }

}