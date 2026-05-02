#pragma once
#include "Core/Component.h"
#include <SFML/System/Vector2.hpp>
class GameObject;
namespace Clicker2 {
    class Clicker2Logic final : public Component {
    public:
        void Update(float _dt) override;
        void OnGUI() override;

        int m_money = 0;
        int m_gems = 0;

        // Click Multiplier
        int m_clickMultiplierLevel = 0;
        int m_clickMultiplierGain = 1;
        float m_clickMultiplierPrice = 50.f;
        static constexpr int MAX_CLICK_MULTIPLIER = 4;

        // Auto-Click
        int m_autoCoinCount = 0;
        float m_autoCoinDelay = 5.0f;
        float m_autoCoinPrice = 20.0f;
        static constexpr int MAX_AUTO_CLICK = 45;

        // Auto-Multiplier
        int m_multiplierLevel = 0;
        int m_multiplierGain = 1;
        float m_multiplierPrice = 80.f;
        static constexpr int MAX_AUTO_MULTIPLIER = 6;

        // Upgrades Gemmes
        bool m_upgradeLuckBought = false;
        bool m_upgradeClickBought = false;
        bool m_upgradeAutoGainBought = false;

        float m_clickMoneyMultiplier = 1.0f;
        float m_autoGainMultiplier = 1.0f;
        int m_gemChance = 75;

        bool m_isVictory = false;
        static constexpr int VICTORY_AMOUNT = 15000;

    private:
        bool  m_canClick = true;
        float m_autoCoinTimer = 0.0f;
        float m_iconDisplayTimer = 0.0f;
        GameObject* m_feedbackIcon = nullptr;
    };
}