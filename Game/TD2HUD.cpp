#include "TD2HUD.h"
#include "TD2GameState.h"
#include "MapData.h"
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <string>

namespace TowerDefense2 {

    static constexpr float WINDOW_W = 960.f;
    static constexpr float BAR_H = 50.f;
    static constexpr float PANEL_Y = 650.f;

    static const sf::Color COL_BG{ 10, 10, 20, 220 };
    static const sf::Color COL_HP_BG{ 80, 20, 20 };
    static const sf::Color COL_HP_FG{ 60, 200, 60 };
    static const sf::Color COL_HP_LOW{ 220, 50, 50 };
    static const sf::Color COL_MONEY{ 255, 215, 0 };
    static const sf::Color COL_WHITE{ 255, 255, 255 };
    static const sf::Color COL_DISABLED{ 120, 120, 120 };
    static const sf::Color COL_SELECTED{ 255, 200, 40 };
    static const sf::Color COL_PANEL_BG{ 20, 20, 40, 200 };

    void TD2HUD::Start()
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
                if (sharedFont.openFromFile(paths[i])) {
                    loaded = true;
                    break;
                }
        }

        if (loaded) {
            m_fontPtr = &sharedFont;
            m_fontLoaded = true;
        }
    }

    void TD2HUD::SetSelectedType(TurretType type, bool holding)
    {
        m_selected = type;
        m_holding = holding;
    }

    void TD2HUD::DrawText(sf::RenderWindow* w, const std::string& txt,
        float x, float y, unsigned sz, sf::Color col)
    {
        if (!m_fontLoaded || !m_fontPtr) return;

        sf::Text shadow(*m_fontPtr, txt, sz);
        shadow.setFillColor(sf::Color(0, 0, 0, 180));
        shadow.setPosition({ x + 2.f, y + 2.f });
        w->draw(shadow);

        sf::Text t(*m_fontPtr, txt, sz);
        t.setFillColor(col);
        t.setPosition({ x, y });
        w->draw(t);
    }

    void TD2HUD::DrawHPBar(sf::RenderWindow* w, int hp, int maxHp,
        float x, float y, float width, float height)
    {
        sf::RectangleShape bg({ width, height });
        bg.setFillColor(COL_HP_BG);
        bg.setPosition({ x, y });
        w->draw(bg);

        float ratio = (maxHp > 0)
            ? std::clamp(static_cast<float>(hp) / maxHp, 0.f, 1.f)
            : 0.f;

        sf::Color barCol = (ratio > 0.4f) ? COL_HP_FG : COL_HP_LOW;

        sf::RectangleShape bar({ width * ratio, height });
        bar.setFillColor(barCol);
        bar.setPosition({ x, y });
        w->draw(bar);

        sf::RectangleShape outline({ width, height });
        outline.setFillColor(sf::Color::Transparent);
        outline.setOutlineColor(sf::Color(200, 200, 200, 120));
        outline.setOutlineThickness(1.f);
        outline.setPosition({ x, y });
        w->draw(outline);
    }

    void TD2HUD::Render(sf::RenderWindow* window)
    {
        if (!window || !m_fontLoaded) return;

        auto& gs = TD2GameState::Get();


		// Interface haut de l'écran
        sf::RectangleShape topBar({ WINDOW_W, BAR_H });
        topBar.setFillColor(COL_BG);
        window->draw(topBar);

        DrawText(window,
            "Base HP",
            20.f, 5.f, 14, COL_WHITE);

        DrawHPBar(window,
            gs.baseHP,
            gs.maxBaseHP,
            20.f, 25.f,
            180.f, 12.f);

        DrawText(window,
            "Wave " + std::to_string(gs.currentWave) +
            " / " + std::to_string(gs.totalWaves),
            750.f, 10.f, 22, sf::Color(100, 200, 255));

        DrawText(window,
            "$ " + std::to_string(gs.money),
            430.f, 10.f, 24, COL_MONEY);

        DrawText(window,
            "Next basic: " + std::to_string(gs.GetBasicTurretCost()) + "$",
            735.f, 35.f, 12, COL_WHITE);


        // GAME OVER
        if (gs.gameOver)
        {
            sf::RectangleShape overlay({ WINDOW_W, 800.f });
            overlay.setFillColor(sf::Color(0, 0, 0, 180));
            window->draw(overlay);

            DrawText(window,
                "GAME OVER",
                300.f, 280.f, 64, sf::Color(255, 60, 60));

            DrawText(window,
                "La base a ete detruite !",
                330.f, 370.f, 22, COL_WHITE);

            return;
        }


        // VICTORY
        if (gs.victory)
        {
            sf::RectangleShape overlay({ WINDOW_W, 800.f });
            overlay.setFillColor(sf::Color(0, 0, 0, 180));
            window->draw(overlay);

            DrawText(window,
                "VICTORY",
                340.f, 260.f, 64, sf::Color(80, 220, 120));

            DrawText(window,
                "Toutes les vagues sont terminees !",
                250.f, 350.f, 22, COL_WHITE);

            DrawText(window,
                "Vous avez defendu la base avec succes",
                250.f, 390.f, 18, sf::Color(180, 255, 180));

            return;
        }

        // Interface bas de l'écran
        sf::RectangleShape panel({ WINDOW_W, 90.f });
        panel.setFillColor(COL_PANEL_BG);
        panel.setPosition({ 0.f, PANEL_Y });
        window->draw(panel);

        // Tourelle Basique
        int basicCost = gs.GetBasicTurretCost();
        bool canBasic = (gs.money >= basicCost);

        {
            bool selected = (m_holding && m_selected == TurretType::BASIC);

            sf::RectangleShape slot({ 80.f, 60.f });
            slot.setFillColor(selected ? COL_SELECTED :
                (canBasic ? sf::Color(60, 100, 180) : sf::Color(50, 50, 50)));

            slot.setPosition({ 60.f, 665.f });
            window->draw(slot);

            DrawText(window, "Basic", 64.f, 668.f, 13,
                canBasic ? COL_WHITE : COL_DISABLED);

            DrawText(window, std::to_string(basicCost) + " $",
                70.f, 695.f, 13,
                canBasic ? COL_MONEY : COL_DISABLED);
        }

        // Tourelle Anti-air
        bool canAA = (gs.money >= 200);

        {
            bool selected = (m_holding && m_selected == TurretType::ANTI_AIR);

            sf::RectangleShape slot({ 80.f, 60.f });
            slot.setFillColor(selected ? COL_SELECTED :
                (canAA ? sf::Color(160, 60, 20) : sf::Color(50, 50, 50)));

            slot.setPosition({ 160.f, 665.f });
            window->draw(slot);

            DrawText(window, "Anti-Air", 163.f, 668.f, 13,
                canAA ? COL_WHITE : COL_DISABLED);

            DrawText(window, "200 $",
                172.f, 695.f, 13,
                canAA ? COL_MONEY : COL_DISABLED);
        }
    }

}