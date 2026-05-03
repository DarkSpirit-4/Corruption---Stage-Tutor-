#include "TDSHUD.h"
#include "TDSGameState.h"
#include "TDSPlayer.h"
#include "Core/Scene.h"
#include "Core/GameObject.h"
#include "Modules/InputModule.h"
#include "Modules/WindowModule.h"
#include "Engine.h"
#include "ModuleManager.h"
#include "Modules/SceneModule.h"
#include "MenuScene.h"
#include <SFML/Graphics.hpp>
#include <string>

namespace TopDown {

    void TDSHUD::Start()
    {
        static sf::Font sharedFont;
        static bool loaded = false;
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

    void TDSHUD::DrawText(sf::RenderWindow* w, const std::string& txt,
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

    void TDSHUD::Render(sf::RenderWindow* window)
    {
        if (!fontLoaded || !window) return;

        auto& gs = TDSGameState::Get();

        // Récupère la vue caméra pour dessiner le HUD en espace écran
        sf::View hudView(sf::FloatRect({ 0.f, 0.f }, { 1000.f, 650.f }));
        sf::View prevView = window->getView();
        window->setView(hudView);

        // ── Flash rouge quand le joueur est touché ──────────────────────────
        if (gs.screenFlash > 0.f)
        {
            gs.screenFlash -= 0.016f;  // approximation (pas de dt ici)
            uint8_t alpha = static_cast<uint8_t>(
                std::min(1.f, gs.screenFlash / 0.4f) * 120.f);
            sf::RectangleShape flash({ 1000.f, 650.f });
            flash.setFillColor(sf::Color(220, 0, 0, alpha));
            window->draw(flash);
        }

        // ── Bandeau haut ────────────────────────────────────────────────────
        sf::RectangleShape bar({ 1000.f, 55.f });
        bar.setFillColor(sf::Color(0, 0, 0, 170));
        window->draw(bar);

        // Score
        std::string scoreStr = "Score: " + std::to_string(gs.score);
        if (gs.scoreMultiplier > 1)
            scoreStr += "  x" + std::to_string(gs.scoreMultiplier) + "!";
        DrawText(window, scoreStr, 10.f, 6.f, 22,
            gs.scoreMultiplier > 1 ? sf::Color(255, 215, 0) : sf::Color::White);

        // Vague
        DrawText(window, "Vague " + std::to_string(gs.wave) + "/3",
            430.f, 6.f, 22, sf::Color(255, 215, 0));

        // Vies (cercles rouges)
        for (int i = 0; i < gs.lives; i++)
        {
            sf::CircleShape h(9.f);
            h.setFillColor(sf::Color(220, 50, 50));
            h.setPosition({ 860.f + i * 26.f, 8.f });
            window->draw(h);
        }

        // ── Barre HP ────────────────────────────────────────────────────────
        Scene* scene = GetOwner()->GetScene();
        TDSPlayer* player = nullptr;
        for (const auto& go : scene->GetGameObjects())
        {
            player = go->GetComponent<TDSPlayer>();
            if (player) break;
        }
        if (player)
        {
            float ratio = std::max(0.f, player->hp / player->maxHp);
            sf::RectangleShape bgBar({ 160.f, 10.f });
            bgBar.setPosition({ 10.f, 34.f });
            bgBar.setFillColor(sf::Color(60, 20, 20));
            window->draw(bgBar);
            sf::RectangleShape hpBar({ 160.f * ratio, 10.f });
            hpBar.setPosition({ 10.f, 34.f });
            hpBar.setFillColor(sf::Color(80, 220, 80));
            window->draw(hpBar);
            DrawText(window, "HP", 175.f, 30.f, 14, sf::Color(180, 255, 180));
        }

        // ── Arme et munitions (bas gauche) ──────────────────────────────────
        {
            sf::RectangleShape weaponBar({ 280.f, 50.f });
            weaponBar.setPosition({ 0.f, 600.f });
            weaponBar.setFillColor(sf::Color(0, 0, 0, 170));
            window->draw(weaponBar);

            auto& w = gs.currentWeapon;
            DrawText(window, w.name, 10.f, 603.f, 18, sf::Color(200, 200, 255));

            if (gs.reloading)
            {
                float prog = gs.reloadTimer / w.reloadTime;
                sf::RectangleShape bgR({ 120.f, 8.f });
                bgR.setPosition({ 10.f, 627.f });
                bgR.setFillColor(sf::Color(60, 60, 20));
                window->draw(bgR);
                sf::RectangleShape rBar({ 120.f * prog, 8.f });
                rBar.setPosition({ 10.f, 627.f });
                rBar.setFillColor(sf::Color(220, 180, 30));
                window->draw(rBar);
                DrawText(window, "Rechargement...", 135.f, 622.f, 13,
                    sf::Color(220, 180, 30));
            }
            else
            {
                // Petits carrés pour les munitions
                int total = w.maxAmmo;
                int cur = w.currentAmmo;
                for (int i = 0; i < total; i++)
                {
                    sf::RectangleShape bullet({ 8.f, 14.f });
                    bullet.setPosition({ 10.f + i * 11.f, 624.f });
                    bullet.setFillColor(i < cur
                        ? sf::Color(255, 230, 60)
                        : sf::Color(60, 60, 60));
                    window->draw(bullet);
                }
                // Touche R
                DrawText(window, "[R] Recharger",
                    10.f + total * 11.f + 8.f, 622.f, 12,
                    sf::Color(140, 140, 140));
            }
        }

        // ── Contrôles (bas centre) 
        DrawText(window,
            "ZQSD/Fleches: deplacer  |  Souris: viser  |  Clic/Espace: tirer  |  R: recharger",
            290.f, 635.f, 12, sf::Color(120, 120, 120));

        // ── Game Over 
        if (gs.gameOver)
        {
            sf::RectangleShape overlay({ 1000.f, 650.f });
            overlay.setFillColor(sf::Color(0, 0, 0, 170));
            window->draw(overlay);
            DrawText(window, "GAME OVER", 310.f, 220.f, 64, sf::Color(255, 60, 60));
            DrawText(window, "Score: " + std::to_string(gs.score),
                380.f, 310.f, 28, sf::Color::White);
            DrawText(window, "Cliquez pour revenir au menu",
                280.f, 370.f, 20, sf::Color(200, 200, 255));
            if (InputModule::GetMouseButtonDown(sf::Mouse::Button::Left))
                Engine::GetInstance()->GetModuleManager()
                ->GetModule<SceneModule>()->SetScene<MenuScene>();
        }

        // ── Victoire 
        if (gs.victory)
        {
            sf::RectangleShape overlay({ 1000.f, 650.f });
            overlay.setFillColor(sf::Color(0, 0, 0, 150));
            window->draw(overlay);
            DrawText(window, "VICTOIRE !", 300.f, 220.f, 64, sf::Color(255, 215, 0));
            DrawText(window, "Score: " + std::to_string(gs.score),
                380.f, 310.f, 28, sf::Color::White);
            DrawText(window, "Cliquez pour revenir au menu",
                280.f, 370.f, 20, sf::Color(200, 200, 255));
            if (InputModule::GetMouseButtonDown(sf::Mouse::Button::Left))
                Engine::GetInstance()->GetModuleManager()
                ->GetModule<SceneModule>()->SetScene<MenuScene>();
        }

        window->setView(prevView);
    }

}