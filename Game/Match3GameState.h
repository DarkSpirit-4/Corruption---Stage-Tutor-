#pragma once

namespace Match3 {

    struct Match3GameState
    {
        static Match3GameState& Get()
        {
            static Match3GameState instance;
            return instance;
        }

        int   score = 0;
        int   level = 1;
        int   combo = 0;
        int   matchCount = 0;
        float timeLeft = 120.f;
        bool  gameOver = false;

        int PointsPerGem() const
        {
            int base = 10 * level;
            if (combo == 0) return base;
            if (combo == 1) return base * 2;
            if (combo == 2) return base * 3;
            return base * 5;
        }

        void AddMatch(int gemCount)
        {
            score += PointsPerGem() * gemCount;
            matchCount++;
            combo++;
            level = 1 + matchCount / 10;
            if (level > 5) level = 5;
        }

        void ResetCombo() { combo = 0; }

        void Reset()
        {
            score = 0; level = 1; combo = 0;
            matchCount = 0; timeLeft = 120.f; gameOver = false;
        }
    };

}