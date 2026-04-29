#include "ClickerHUD.h"
#include "ClickerComponent.h"
#include "Core/Scene.h"
#include "Core/GameObject.h"
#include "InputModule.h"
#include <string>

namespace Clicker {

    void ClickerHUD::Start()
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

        // Trouve le ClickerComponent dans la scène
        Scene* scene = GetOwner()->GetScene();
        for (const auto& go : scene->GetGameObjects())
        {
            clicker = go->GetComponent<ClickerComponent>();
            if (clicker) break;
        }

        // Définit les boutons d'upgrade (côté droit)
        upgrades[0] = { sf::Vector2f(720.f, 120.f), sf::Vector2f(240.f, 70.f), "x2 Points",    50,  0 };
        upgrades[1] = { sf::Vector2f(720.f, 220.f), sf::Vector2f(240.f, 70.f), "Auto-Clicker", 100, 1 };
    }

    void ClickerHUD::DrawText(sf::RenderWindow* w, const std::string& txt,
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

    void ClickerHUD::DrawButton(sf::RenderWindow* w, const UpgradeBtn& btn, bool canAfford)
    {
        sf::RectangleShape bg(btn.size);
        bg.setPosition(btn.position);
        bg.setFillColor(canAfford ? sf::Color(60, 120, 60) : sf::Color(80, 80, 80));
        bg.setOutlineColor(sf::Color(200, 200, 200));
        bg.setOutlineThickness(2.f);
        w->draw(bg);
        DrawText(w, btn.label,
            btn.position.x + 10.f, btn.position.y + 8.f, 18, sf::Color::White);
        DrawText(w, "Cout: " + std::to_string(btn.cost) + " pts",
            btn.position.x + 10.f, btn.position.y + 36.f, 16,
            canAfford ? sf::Color(180, 255, 180) : sf::Color(180, 180, 180));
    }

    void ClickerHUD::Update(float dt)
    {
        if (!clicker) return;

        // Mise à jour du coût des upgrades selon le niveau
        upgrades[0].cost = 50 * (clicker->multiplierLevel + 1);
        upgrades[1].cost = 100 * (clicker->autoClickerLevel + 1);

        // Clic sur les boutons d'upgrade
        if (!InputModule::GetMouseButtonDown(sf::Mouse::Button::Left)) return;
        Maths::Vector2i mouse = InputModule::GetMousePosition();
        sf::Vector2f    mf = sf::Vector2f(mouse.x, mouse.y);

        for (auto& btn : upgrades)
        {
            sf::FloatRect rect(btn.position, btn.size);
            if (!rect.contains(mf)) continue;
            if (clicker->score < btn.cost) continue;

            clicker->score -= btn.cost;
            if (btn.type == 0)
            {
                clicker->multiplierLevel++;
                clicker->pointsPerClick = 1 << clicker->multiplierLevel;
            }
            else
            {
                clicker->autoClickerLevel++;
                clicker->autoClickRate = clicker->autoClickerLevel;
            }
        }
    }

    void ClickerHUD::Render(sf::RenderWindow* window)
    {
        if (!fontLoaded || !clicker) return;

        // Fond gauche (stats)
        sf::RectangleShape statBg(sf::Vector2f(700.f, 80.f));
        statBg.setFillColor(sf::Color(0, 0, 0, 140));
        statBg.setPosition({ 0.f, 0.f });
        window->draw(statBg);

        DrawText(window, "Score: " + std::to_string(clicker->score),
            10.f, 10.f, 28, sf::Color(255, 215, 0));
        DrawText(window, "Clics: x" + std::to_string(clicker->pointsPerClick)
            + "   Auto: " + std::to_string(clicker->autoClickRate) + "/s",
            10.f, 44.f, 18, sf::Color(200, 200, 200));

        sf::RectangleShape upgBg(sf::Vector2f(260.f, 500.f));
        upgBg.setFillColor(sf::Color(0, 0, 0, 120));
        upgBg.setPosition(sf::Vector2f(710.f, 90.f));
        window->draw(upgBg);
        DrawText(window, "AMELIORATIONS", 720.f, 95.f, 18, sf::Color::White);

        for (const auto& btn : upgrades)
            DrawButton(window, btn, clicker->score >= btn.cost);

        // Instructions
        DrawText(window, "Cliquez sur le cercle !", 340.f, 530.f, 18, sf::Color(180, 180, 180));
    }
}