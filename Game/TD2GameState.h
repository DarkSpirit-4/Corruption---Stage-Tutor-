#pragma once

namespace TowerDefense2 {

    struct TD2GameState
    {
        static TD2GameState& Get()
        {
            static TD2GameState instance;
            return instance;
        }

        int  baseHP = 10;
        int  maxBaseHP = 10;
        int  money = 200;

        bool gameOver = false;

        // ?? VICTOIRE
        bool victory = false;

        int  currentWave = 1;
        int  totalWaves = 10;
        int  enemiesAlive = 0;

        int basicTurretCount = 0;

        int GetBasicTurretCost() const {
            if (basicTurretCount < 2) return 150;
            return 150 + (basicTurretCount - 1) * 75;
        }

        void Reset()
        {
            baseHP = 10;
            maxBaseHP = 10;
            money = 200;

            gameOver = false;
            victory = false;

            currentWave = 1;
            totalWaves = 10;
            enemiesAlive = 0;

            basicTurretCount = 0;
        }
    };

}