#include "TDSHUD.h"
#include "TDSGameState.h"
#include "TDSPlayer.h"
#include "Core/Scene.h"
#include "Core/GameObject.h"
#include "Modules/InputModule.h"
#include "Engine.h"
#include "ModuleManager.h"
#include "Modules/SceneModule.h"
#include "MenuScene.h"
#include <SFML/Graphics.hpp>

namespace TopDown {

    void TDSHUD::Start()
    {
        fontLoaded = font.openFromFile("C:/Windows/Fonts/arial.ttf");
        if (!fontLoaded)
            fontLoaded = font.openFromFile("arial.ttf");
    }

    void TDSHUD::DrawText(sf::RenderWindow* w, const std::string& txt,
        float x, float y, unsigned sz, sf::Color col)
    {
        if (!fontLoaded) return;
        sf::Text shadow(font, txt, sz);
        shadow.setFillColor(sf::Color(0, 0, 0, 160));
        shadow.setPosition({ x + 2.f, y + 2.f });
        w->draw(shadow);
        sf::Text t(font, txt, sz);
        t.setFillColor(col);
        t.setPosition({ x, y });
        w->draw(t);
    }

    void TDSHUD::Render(sf::RenderWindow* window)
    {
        if (!fontLoaded) return;
        auto& gs = TDSGameState::Get();

        // Bandeau haut
        sf::RectangleShape bar({ 1000.f, 40.f });
        bar.setFillColor(sf::Color(0, 0, 0, 160));
        window->draw(bar);

        DrawText(window, "Score: " + std::to_string(gs.score),
            10.f, 6.f, 22, sf::Color::White);
        DrawText(window, "Vague: " + std::to_string(gs.wave) + "/3",
            420.f, 6.f, 22, sf::Color(255, 215, 0));

        // Vies (coeurs rouges)
        for (int i = 0; i < gs.lives; i++)
        {
            sf::CircleShape h(10.f);
            h.setFillColor(sf::Color(220, 50, 50));
            h.setPosition({ 860.f + i * 28.f, 9.f });
            window->draw(h);
        }

        // Barre HP du joueur
        Scene* scene = GetOwner()->GetScene();
        TDSPlayer* player = nullptr;
        for (const auto& go : scene->GetGameObjects())
        {
            player = go->GetComponent<TDSPlayer>();
            if (player) break;
        }

        if (player)
        {
            float barW = 150.f;
            float ratio = std::max(0.f, player->hp / player->maxHp);
            sf::RectangleShape bgBar({ barW, 10.f });
            bgBar.setPosition({ 10.f, 42.f });
            bgBar.setFillColor(sf::Color(60, 20, 20));
            window->draw(bgBar);
            sf::RectangleShape hpBar({ barW * ratio, 10.f });
            hpBar.setPosition({ 10.f, 42.f });
            hpBar.setFillColor(sf::Color(80, 220, 80));
            window->draw(hpBar);
            DrawText(window, "HP", 165.f, 38.f, 14, sf::Color(180, 255, 180));
        }

        // Contrôles (affiché en bas)
        DrawText(window, "ZQSD / Fleches: deplacement  |  Souris: viser  |  Clic G / Espace: tirer",
            160.f, 578.f, 14, sf::Color(160, 160, 160));

        // Vague prochaine
        if (gs.wave <= 3)
        {
            std::string waveMsg = "Vague " + std::to_string(gs.wave) + " / 3";
            DrawText(window, waveMsg, 440.f, 6.f, 22, sf::Color(255, 215, 0));
        }

        // Game Over
        if (gs.gameOver)
        {
            sf::RectangleShape overlay({ 1000.f, 600.f });
            overlay.setFillColor(sf::Color(0, 0, 0, 170));
            window->draw(overlay);
            DrawText(window, "GAME OVER", 330.f, 210.f, 64, sf::Color(255, 60, 60));
            DrawText(window, "Score: " + std::to_string(gs.score),
                380.f, 300.f, 28, sf::Color::White);
            DrawText(window, "Cliquez pour revenir au menu",
                280.f, 360.f, 20, sf::Color(200, 200, 255));
            if (InputModule::GetMouseButtonDown(sf::Mouse::Button::Left))
                Engine::GetInstance()->GetModuleManager()
                ->GetModule<SceneModule>()->SetScene<MenuScene>();
        }

        // Victoire
        if (gs.victory)
        {
            sf::RectangleShape overlay({ 1000.f, 600.f });
            overlay.setFillColor(sf::Color(0, 0, 0, 150));
            window->draw(overlay);
            DrawText(window, "VICTOIRE !", 320.f, 210.f, 64, sf::Color(255, 215, 0));
            DrawText(window, "Score: " + std::to_string(gs.score),
                380.f, 300.f, 28, sf::Color::White);
            DrawText(window, "Cliquez pour revenir au menu",
                280.f, 360.f, 20, sf::Color(200, 200, 255));
            if (InputModule::GetMouseButtonDown(sf::Mouse::Button::Left))
                Engine::GetInstance()->GetModuleManager()
                ->GetModule<SceneModule>()->SetScene<MenuScene>();
        }
    }

}