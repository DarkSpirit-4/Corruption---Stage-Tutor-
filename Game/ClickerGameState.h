#pragma once
#include <string>

namespace Clicker {

    struct ClickerGameState
    {
        static ClickerGameState& Get()
        {
            static ClickerGameState instance;
            return instance;
        }

        long long score = 0;
        long long totalEarned = 0;
        int       clickPower = 1;
        float     perSecond = 0.f;

        int cursors = 0;
        int mines = 0;
        int factories = 0;
        int labs = 0;
        int ships = 0;

        float bonusMultiplier = 1.f;
        float bonusTimer = 0.f;

        long long victoryGoal = 1000000LL;
        bool      victory = false;
        float     elapsedTime = 0.f;

        void Reset()
        {
            score = 0; totalEarned = 0; clickPower = 1; perSecond = 0.f;
            cursors = 0; mines = 0; factories = 0; labs = 0; ships = 0;
            bonusMultiplier = 1.f; bonusTimer = 0.f;
            victory = false; elapsedTime = 0.f;
        }

        void AddScore(long long amount)
        {
            long long earned = static_cast<long long>(amount * bonusMultiplier);
            score += earned;
            totalEarned += earned;
            if (score >= victoryGoal) victory = true;
        }

        bool Spend(long long cost)
        {
            if (score < cost) return false;
            score -= cost;
            return true;
        }

        void RecalcPerSecond()
        {
            perSecond = cursors * 0.1f
                + mines * 0.5f
                + factories * 4.f
                + labs * 20.f
                + ships * 100.f;
        }

        static std::string FormatNumber(long long n)
        {
            if (n >= 1000000LL) return std::to_string(n / 1000000LL) + "M";
            if (n >= 1000LL)    return std::to_string(n / 1000LL) + "K";
            return std::to_string(n);
        }
    };
}