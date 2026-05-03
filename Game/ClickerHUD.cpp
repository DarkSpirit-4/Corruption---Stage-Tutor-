#include "ClickerHUD.h"
#include "ClickerGameState.h"
#include "InputModule.h"
#include "Engine.h"
#include "ModuleManager.h"
#include "Modules/SceneModule.h"
#include "MenuScene.h"
#include <cmath>
#include <string>

namespace Clicker {

    using GS = ClickerGameState;

    static sf::Font& GetFont()
    {
        static sf::Font font;
        static bool loaded = false;
        if (!loaded)
        {
            const char* paths[] = {
                "C:/Windows/Fonts/arial.ttf",
                "C:/Windows/Fonts/segoeui.ttf",
                "arial.ttf", nullptr
            };
            for (int i = 0; paths[i]; ++i)
                if (font.openFromFile(paths[i])) { loaded = true; break; }
        }
        return font;
    }

    void ClickerHUD::Start()
    {
        fontPtr = &GetFont();
        fontLoaded = fontPtr != nullptr;
        clickUpgrade = { 50LL, 0 };
    }

    void ClickerHUD::DrawText(sf::RenderWindow* w, const std::string& txt,
        float x, float y, unsigned sz, sf::Color col)
    {
        if (!fontLoaded) return;
        sf::Text shadow(*fontPtr, txt, sz);
        shadow.setFillColor(sf::Color(0, 0, 0, 160));
        shadow.setPosition({ x + 1.f, y + 1.f });
        w->draw(shadow);
        sf::Text t(*fontPtr, txt, sz);
        t.setFillColor(col);
        t.setPosition({ x, y });
        w->draw(t);
    }

    void ClickerHUD::DrawProgressBar(sf::RenderWindow* w,
        float x, float y, float bw, float bh, float ratio, sf::Color fill)
    {
        sf::RectangleShape bg({ bw, bh });
        bg.setPosition({ x, y });
        bg.setFillColor(sf::Color(40, 40, 40, 200));
        w->draw(bg);
        sf::RectangleShape bar({ bw * std::min(1.f, ratio), bh });
        bar.setPosition({ x, y });
        bar.setFillColor(fill);
        w->draw(bar);
    }

    void ClickerHUD::DrawBuildingButton(sf::RenderWindow* w,
        const Building& b, float y, bool canAfford)
    {
        const float bx = 720.f, bw = 270.f, bh = 70.f;

        sf::RectangleShape bg({ bw, bh });
        bg.setPosition({ bx, y });
        bg.setFillColor(canAfford ? sf::Color(40, 80, 40, 220)
            : sf::Color(50, 50, 50, 200));
        bg.setOutlineColor(canAfford ? sf::Color(100, 200, 100)
            : sf::Color(80, 80, 80));
        bg.setOutlineThickness(2.f);
        w->draw(bg);

        DrawText(w, std::string(b.name) + " (" + std::to_string(b.owned) + ")",
            bx + 8.f, y + 4.f, 17,
            canAfford ? sf::Color(180, 255, 180) : sf::Color(160, 160, 160));

        DrawText(w, b.desc, bx + 8.f, y + 26.f, 13, sf::Color(140, 190, 140));

        DrawText(w, "Cout: " + GS::FormatNumber(b.CurrentCost()),
            bx + 8.f, y + 46.f, 14,
            canAfford ? sf::Color(255, 215, 0) : sf::Color(140, 100, 40));
    }

    void ClickerHUD::DrawBonusIndicator(sf::RenderWindow* w)
    {
        auto& gs = GS::Get();
        if (gs.bonusTimer <= 0.f) return;

        float alpha = std::min(1.f, gs.bonusTimer) * 255.f;
        sf::RectangleShape bar({ 300.f, 36.f });
        bar.setPosition({ 350.f, 0.f });
        bar.setFillColor(gs.bonusMultiplier >= 5.f
            ? sf::Color(200, 20, 20, static_cast<uint8_t>(alpha * 0.8f))
            : sf::Color(180, 140, 0, static_cast<uint8_t>(alpha * 0.8f)));
        w->draw(bar);

        std::string txt = "BONUS x" + std::to_string(static_cast<int>(gs.bonusMultiplier))
            + "  (" + std::to_string(static_cast<int>(gs.bonusTimer + 1)) + "s)";
        DrawText(w, txt, 370.f, 6.f, 20,
            sf::Color(255, 255, 100, static_cast<uint8_t>(alpha)));
    }

    void ClickerHUD::DrawVictoryScreen(sf::RenderWindow* w)
    {
        auto& gs = GS::Get();

        sf::RectangleShape overlay({ 1000.f, 650.f });
        overlay.setFillColor(sf::Color(0, 0, 0, 180));
        w->draw(overlay);

        DrawText(w, "VICTOIRE !", 310.f, 180.f, 72, sf::Color(255, 215, 0));
        DrawText(w, "Objectif atteint : 1 000 000 points !",
            185.f, 280.f, 22, sf::Color::White);

        int minutes = static_cast<int>(gs.elapsedTime) / 60;
        int seconds = static_cast<int>(gs.elapsedTime) % 60;
        DrawText(w, "Temps : " + std::to_string(minutes) + "m "
            + std::to_string(seconds) + "s",
            370.f, 330.f, 22, sf::Color(200, 220, 255));
        DrawText(w, "Total gagne : " + GS::FormatNumber(gs.totalEarned),
            320.f, 370.f, 20, sf::Color(180, 255, 180));

        sf::RectangleShape btn({ 220.f, 50.f });
        btn.setPosition({ 390.f, 440.f });
        btn.setFillColor(sf::Color(60, 100, 180));
        btn.setOutlineColor(sf::Color::White);
        btn.setOutlineThickness(2.f);
        w->draw(btn);
        DrawText(w, "Retour au menu", 408.f, 452.f, 18, sf::Color::White);

        if (InputModule::GetMouseButtonDown(sf::Mouse::Button::Left))
        {
            Maths::Vector2i m = InputModule::GetMousePosition();
            if (sf::FloatRect({ 390.f, 440.f }, { 220.f, 50.f })
                .contains(sf::Vector2f(m.x, m.y)))
                Engine::GetInstance()->GetModuleManager()
                ->GetModule<SceneModule>()->SetScene<MenuScene>();
        }
    }

    void ClickerHUD::Update(float dt)
    {
        auto& gs = GS::Get();
        if (gs.victory) return;
        if (!InputModule::GetMouseButtonDown(sf::Mouse::Button::Left)) return;

        Maths::Vector2i mouse = InputModule::GetMousePosition();
        sf::Vector2f    mf = { static_cast<float>(mouse.x),
                                  static_cast<float>(mouse.y) };

        // Upgrade clic
        if (sf::FloatRect({ 10.f, 100.f }, { 200.f, 50.f }).contains(mf))
        {
            if (gs.Spend(clickUpgrade.cost))
            {
                clickUpgrade.level++;
                gs.clickPower = 1 << clickUpgrade.level;
                clickUpgrade.cost = 50LL * (1LL << clickUpgrade.level);
            }
        }

        // Bâtiments
        float by = 170.f;
        for (int i = 0; i < (int)buildings.size(); ++i)
        {
            auto& b = buildings[i];
            if (sf::FloatRect({ 720.f, by }, { 270.f, 70.f }).contains(mf))
            {
                if (gs.Spend(b.CurrentCost()))
                {
                    b.owned++;
                    switch (i)
                    {
                    case 0: gs.cursors++;   break;
                    case 1: gs.mines++;     break;
                    case 2: gs.factories++; break;
                    case 3: gs.labs++;      break;
                    case 4: gs.ships++;     break;
                    }
                    gs.RecalcPerSecond();
                }
            }
            by += 76.f;
        }
    }

    void ClickerHUD::Render(sf::RenderWindow* window)
    {
        if (!fontLoaded) return;
        auto& gs = GS::Get();

        if (gs.victory) { DrawVictoryScreen(window); return; }

        sf::RectangleShape leftBg({ 700.f, 160.f });
        leftBg.setFillColor(sf::Color(0, 0, 0, 160));
        window->draw(leftBg);

        DrawText(window, GS::FormatNumber(gs.score) + " pts",
            10.f, 8.f, 32, sf::Color(255, 215, 0));

        float ratio = static_cast<float>(gs.score)
            / static_cast<float>(gs.victoryGoal);
        DrawProgressBar(window, 10.f, 50.f, 500.f, 16.f, ratio,
            sf::Color(80, 200, 80));
        DrawText(window, GS::FormatNumber(gs.victoryGoal) + " objectif",
            518.f, 46.f, 14, sf::Color(180, 255, 180));

        DrawText(window, "Clics: x" + std::to_string(gs.clickPower)
            + "   Auto: " + GS::FormatNumber(
                static_cast<long long>(gs.perSecond)) + "/s",
            10.f, 74.f, 18, sf::Color(200, 200, 200));

        bool canAfford = gs.score >= clickUpgrade.cost;
        sf::RectangleShape clickBtn({ 200.f, 50.f });
        clickBtn.setPosition({ 10.f, 100.f });
        clickBtn.setFillColor(canAfford ? sf::Color(60, 80, 160)
            : sf::Color(50, 50, 80));
        clickBtn.setOutlineColor(sf::Color(120, 140, 220));
        clickBtn.setOutlineThickness(2.f);
        window->draw(clickBtn);
        DrawText(window, "Pouvoir de clic", 14.f, 103.f, 15, sf::Color::White);
        DrawText(window, "Cout: " + GS::FormatNumber(clickUpgrade.cost),
            14.f, 123.f, 13,
            canAfford ? sf::Color(255, 215, 0) : sf::Color(140, 100, 40));
        DrawText(window, "Niv." + std::to_string(clickUpgrade.level)
            + "  ->  x" + std::to_string(gs.clickPower),
            220.f, 112.f, 14, sf::Color(180, 200, 255));

        sf::RectangleShape rightBg({ 275.f, 570.f });
        rightBg.setPosition({ 718.f, 75.f });
        rightBg.setFillColor(sf::Color(0, 0, 0, 150));
        window->draw(rightBg);

        DrawText(window, "BATIMENTS", 738.f, 80.f, 18, sf::Color(200, 200, 255));
        DrawText(window, GS::FormatNumber(
            static_cast<long long>(gs.perSecond)) + "/sec total",
            738.f, 104.f, 13, sf::Color(160, 200, 160));

        float by = 128.f;
        for (const auto& b : buildings)
        {
            DrawBuildingButton(window, b, by, gs.score >= b.CurrentCost());
            by += 76.f;
        }

        DrawText(window, "Cliquez sur la cible !  Objectif : 1 000 000 pts",
            10.f, 622.f, 15, sf::Color(160, 160, 160));

        DrawBonusIndicator(window);
    }
}