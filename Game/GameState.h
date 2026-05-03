#pragma once

namespace TowerDefence {

    struct GameState
    {
        static GameState& Get()
        {
            static GameState instance;
            return instance;
        }

        int   playerHP = 20;
        int   money = 200;
        int   currentWave = 1;
        int   maxWaves = 5;     
        bool  gameOver = false;
        bool  victory = false;

        void Reset()
        {
            playerHP = 20;
            money = 200;
            currentWave = 1;
            maxWaves = 5;
            gameOver = false;
            victory = false;
        }
    };
}