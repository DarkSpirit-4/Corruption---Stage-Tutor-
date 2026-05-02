#include "Clicker2HUD.h"
#include "Clicker2Logic.h"
#include "Engine.h"
#include "Core/Scene.h"
#include "Core/GameObject.h"
#include "Modules/InputModule.h"
#include "Modules/WindowModule.h"
#include <iostream>

namespace Clicker2 {

    void Clicker2HUD::Awake() {
        auto* scene = GetOwner()->GetScene();
        GameObject* logicObj = scene->FindGameObject("MainClicker");
        if (logicObj)
            m_logic = logicObj->GetComponent<Clicker2Logic>();
        else
            std::cout << "[ERROR] HUD : MainClicker introuvable !" << std::endl;

        if (!m_fontLoaded)
            m_fontLoaded = m_font.openFromFile("C:/Windows/Fonts/arial.ttf");

        m_clickMultiplierBtn.rect = sf::FloatRect({ 20.f, 100.f }, { 220.f, 100.f });
        m_clickMultiplierBtn.label = "Click Multiplier";

        m_autoCoinBtn.rect = sf::FloatRect({ 20.f, 215.f }, { 220.f, 100.f });
        m_autoCoinBtn.label = "Auto-Click";

        m_autoMultiplierBtn.rect = sf::FloatRect({ 20.f, 330.f }, { 220.f, 100.f });
        m_autoMultiplierBtn.label = "Auto-Multiplier";

        m_gemLuckBtn.rect = sf::FloatRect({ 20.f,  550.f }, { 270.f, 130.f });
        m_gemLuckBtn.label = "Chance Gemme";
        m_gemClickBtn.rect = sf::FloatRect({ 315.f, 550.f }, { 270.f, 130.f });
        m_gemClickBtn.label = "Clic Booste";
        m_gemAutoBtn.rect = sf::FloatRect({ 610.f, 550.f }, { 270.f, 130.f });
        m_gemAutoBtn.label = "Auto Booste";
    }

    void Clicker2HUD::Update(float _dt) {

        if (!m_logic || m_logic->m_isVictory) return;

        auto* input = Engine::GetInstance()->GetModuleManager()->GetModule<InputModule>();
        if (!input->GetMouseButtonDown(sf::Mouse::Button::Left)) return;

        Maths::Vector2i mPos = InputModule::GetMousePosition();
        sf::Vector2f mouseF(static_cast<float>(mPos.x), static_cast<float>(mPos.y));

        // Achat du (Click Multiplier)
        if (m_clickMultiplierBtn.rect.contains(mouseF)) {
            if (m_logic->m_clickMultiplierLevel < Clicker2Logic::MAX_CLICK_MULTIPLIER &&
                m_logic->m_money >= (int)m_logic->m_clickMultiplierPrice) {
                m_logic->m_money -= (int)m_logic->m_clickMultiplierPrice;
                m_logic->m_clickMultiplierLevel++;
                m_logic->m_clickMultiplierGain *= 2;
                m_logic->m_clickMultiplierPrice *= 5.f;
            }
        }

        // Achat du (Auto Click)
        if (m_autoCoinBtn.rect.contains(mouseF)) {
            if (m_logic->m_autoCoinCount < Clicker2Logic::MAX_AUTO_CLICK &&
                m_logic->m_money >= (int)m_logic->m_autoCoinPrice) {
                m_logic->m_money -= (int)m_logic->m_autoCoinPrice;
                m_logic->m_autoCoinCount++;
                m_logic->m_autoCoinPrice *= 1.10f;
                m_logic->m_autoCoinDelay = std::max(0.5f, m_logic->m_autoCoinDelay - 0.1f);
            }
        }

        // Achat du (Auto Multiplier)
        if (m_autoMultiplierBtn.rect.contains(mouseF)) {
            if (m_logic->m_multiplierLevel < Clicker2Logic::MAX_AUTO_MULTIPLIER &&
                m_logic->m_money >= (int)m_logic->m_multiplierPrice) {
                m_logic->m_money -= (int)m_logic->m_multiplierPrice;
                m_logic->m_multiplierLevel++;
                m_logic->m_multiplierGain *= 2;
                m_logic->m_multiplierPrice *= 1.5f;
            }
        }

        // Achat du (Chance Gemmes)
        if (!m_logic->m_upgradeLuckBought && m_gemLuckBtn.rect.contains(mouseF)) {
            if (m_logic->m_gems >= 6) {
                m_logic->m_gems -= 6;
                m_logic->m_upgradeLuckBought = true;
                m_logic->m_gemChance = 50;
            }
        }

        // Achat du (Click Boost)
        if (!m_logic->m_upgradeClickBought && m_gemClickBtn.rect.contains(mouseF)) {
            if (m_logic->m_gems >= 6) {
                m_logic->m_gems -= 6;
                m_logic->m_upgradeClickBought = true;
                m_logic->m_clickMoneyMultiplier *= 1.5f;
            }
        }

        // Achat du (Auto Boost)
        if (!m_logic->m_upgradeAutoGainBought && m_gemAutoBtn.rect.contains(mouseF)) {
            if (m_logic->m_gems >= 6) {
                m_logic->m_gems -= 6;
                m_logic->m_upgradeAutoGainBought = true;
                m_logic->m_autoGainMultiplier *= 1.5f;
            }
        }
    }

    void Clicker2HUD::Render(sf::RenderWindow* _window) {
        if (!m_fontLoaded || !m_logic) return;

        // Ecran de Victoire
        if (m_logic->m_isVictory) {
            sf::RectangleShape overlay({ 900.f, 700.f });
            overlay.setPosition({ 0.f, 0.f });
            overlay.setFillColor(sf::Color(0, 0, 0, 180));
            _window->draw(overlay);

            sf::Text victoryTxt(m_font, "VICTOIRE !", 80);
            victoryTxt.setFillColor(sf::Color(255, 215, 0));
            victoryTxt.setStyle(sf::Text::Bold);
            victoryTxt.setOrigin({ victoryTxt.getLocalBounds().size.x / 2.f,
                                   victoryTxt.getLocalBounds().size.y / 2.f });
            victoryTxt.setPosition({ 450.f, 280.f });
            _window->draw(victoryTxt);

            sf::Text subTxt(m_font, "Vous avez atteint $15 000 !", 35);
            subTxt.setFillColor(sf::Color::White);
            subTxt.setOrigin({ subTxt.getLocalBounds().size.x / 2.f, 0.f });
            subTxt.setPosition({ 450.f, 380.f });
            _window->draw(subTxt);

            return;
        }

        // MONNAIE
        sf::Text scoreTxt(m_font, "$ " + std::to_string(m_logic->m_money), 40);
        scoreTxt.setFillColor(sf::Color::Yellow);
        scoreTxt.setOrigin({ scoreTxt.getLocalBounds().size.x / 2.f, 0.f });
        scoreTxt.setPosition({ 450.f, 20.f });
        _window->draw(scoreTxt);

        // GEMMES
        sf::Text gemsTxt(m_font, "Gems : " + std::to_string(m_logic->m_gems), 28);
        gemsTxt.setFillColor(sf::Color(100, 200, 255));
        gemsTxt.setOrigin({ gemsTxt.getLocalBounds().size.x / 2.f, 0.f });
        gemsTxt.setPosition({ 450.f, 70.f });
        _window->draw(gemsTxt);

        // BOUTON CLICK MULTIPLIER
        bool clickMax = (m_logic->m_clickMultiplierLevel >= Clicker2Logic::MAX_CLICK_MULTIPLIER);
        DrawMoneyButton(_window, m_clickMultiplierBtn,
            !clickMax && m_logic->m_money >= (int)m_logic->m_clickMultiplierPrice,
            (int)m_logic->m_clickMultiplierPrice,
            "Niveau : " + std::to_string(m_logic->m_clickMultiplierLevel) +
            " / " + std::to_string(Clicker2Logic::MAX_CLICK_MULTIPLIER),
            "Gain clic : x" + std::to_string(m_logic->m_clickMultiplierGain),
            clickMax);

        // BOUTON AUTO-CLICK
        bool autoClickMax = (m_logic->m_autoCoinCount >= Clicker2Logic::MAX_AUTO_CLICK);
        std::string delayStr = std::to_string(m_logic->m_autoCoinDelay).substr(0, 3) + "s";
        DrawMoneyButton(_window, m_autoCoinBtn,
            !autoClickMax && m_logic->m_money >= (int)m_logic->m_autoCoinPrice,
            (int)m_logic->m_autoCoinPrice,
            "Niveau : " + std::to_string(m_logic->m_autoCoinCount) +
            " / " + std::to_string(Clicker2Logic::MAX_AUTO_CLICK),
            "Vitesse : " + delayStr,
            autoClickMax);

        // BOUTON AUTO-MULTIPLIER
        bool autoMultMax = (m_logic->m_multiplierLevel >= Clicker2Logic::MAX_AUTO_MULTIPLIER);
        DrawMoneyButton(_window, m_autoMultiplierBtn,
            !autoMultMax && m_logic->m_money >= (int)m_logic->m_multiplierPrice,
            (int)m_logic->m_multiplierPrice,
            "Niveau : " + std::to_string(m_logic->m_multiplierLevel) +
            " / " + std::to_string(Clicker2Logic::MAX_AUTO_MULTIPLIER),
            "Gain auto : x" + std::to_string(m_logic->m_multiplierGain),
            autoMultMax);

        // BOUTONS GEMMES
        DrawGemButton(_window, m_gemLuckBtn,
            m_logic->m_upgradeLuckBought,
            m_logic->m_gems >= 5,
            "Chances de gemmes augmentees");

        DrawGemButton(_window, m_gemClickBtn,
            m_logic->m_upgradeClickBought,
            m_logic->m_gems >= 8,
            "Multiplie les gains du click de 1.5x");

        DrawGemButton(_window, m_gemAutoBtn,
            m_logic->m_upgradeAutoGainBought,
            m_logic->m_gems >= 8,
            "Multiplie les gains de l'auto-click de 1.5x");
    }

    void Clicker2HUD::DrawMoneyButton(sf::RenderWindow* w, const UpgradeUI& ui,
        bool canAfford, int price,
        const std::string& levelStr,
        const std::string& infoStr,
        bool isMaxed) {

        sf::Color bgColor;
        if (isMaxed)         bgColor = sf::Color(120, 90, 10, 200);
        else if (canAfford)  bgColor = sf::Color(50, 150, 50, 200);
        else                 bgColor = sf::Color(100, 100, 100, 200);

        sf::RectangleShape box(ui.rect.size);
        box.setPosition(ui.rect.position);
        box.setFillColor(bgColor);
        box.setOutlineThickness(2.f);
        box.setOutlineColor(isMaxed ? sf::Color(255, 200, 0) : sf::Color::White);
        w->draw(box);

        sf::Text nameTxt(m_font, ui.label, 20);
        nameTxt.setFillColor(sf::Color::White);
        nameTxt.setStyle(sf::Text::Bold);
        nameTxt.setPosition({ ui.rect.position.x + 10.f, ui.rect.position.y + 8.f });
        w->draw(nameTxt);

        sf::Text levelTxt(m_font, levelStr, 16);
        levelTxt.setFillColor(isMaxed ? sf::Color(255, 200, 0) : sf::Color(200, 200, 200));
        levelTxt.setPosition({ ui.rect.position.x + 10.f, ui.rect.position.y + 32.f });
        w->draw(levelTxt);

        sf::Text infoTxt(m_font, infoStr, 16);
        infoTxt.setFillColor(sf::Color(100, 220, 255));
        infoTxt.setPosition({ ui.rect.position.x + 10.f, ui.rect.position.y + 52.f });
        w->draw(infoTxt);

        std::string priceStr = isMaxed ? "NIVEAU MAX" : "Prix : $" + std::to_string(price);
        sf::Text priceTxt(m_font, priceStr, 16);
        priceTxt.setFillColor(isMaxed ? sf::Color(255, 200, 0) : (canAfford ? sf::Color::Yellow : sf::Color(200, 80, 80)));
        priceTxt.setPosition({ ui.rect.position.x + 10.f, ui.rect.position.y + 72.f });
        w->draw(priceTxt);
    }

    void Clicker2HUD::DrawGemButton(sf::RenderWindow* w, const UpgradeUI& ui,
        bool bought, bool canAfford, const std::string& desc) {

        sf::Color bgColor;
        if (bought)         bgColor = sf::Color(60, 60, 60, 200);
        else if (canAfford) bgColor = sf::Color(120, 50, 180, 200);
        else                bgColor = sf::Color(80, 40, 100, 200);

        sf::RectangleShape box(ui.rect.size);
        box.setPosition(ui.rect.position);
        box.setFillColor(bgColor);
        box.setOutlineThickness(2.f);
        box.setOutlineColor(bought ? sf::Color(150, 150, 150) : sf::Color(200, 150, 255));
        w->draw(box);

        sf::Text nameTxt(m_font, ui.label, 18);
        nameTxt.setFillColor(bought ? sf::Color(150, 150, 150) : sf::Color::White);
        nameTxt.setStyle(sf::Text::Bold);
        nameTxt.setPosition({ ui.rect.position.x + 10.f, ui.rect.position.y + 8.f });
        w->draw(nameTxt);

        sf::Text descTxt(m_font, desc, 15);
        descTxt.setFillColor(sf::Color(200, 200, 200));
        descTxt.setPosition({ ui.rect.position.x + 10.f, ui.rect.position.y + 35.f });
        w->draw(descTxt);

        std::string statusStr = bought ? "ACHETE" : "Prix : 6 Gems";
        sf::Text priceTxt(m_font, statusStr, 15);
        priceTxt.setFillColor(bought ? sf::Color(100, 200, 100) : (canAfford ? sf::Color(200, 150, 255) : sf::Color(200, 80, 80)));
        priceTxt.setPosition({ ui.rect.position.x + 10.f, ui.rect.position.y + 60.f });
        w->draw(priceTxt);
    }
}