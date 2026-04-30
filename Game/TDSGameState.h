#pragma once

namespace TopDown {

    struct TDSGameState
    {
        static TDSGameState& Get()
        {
            static TDSGameState instance;
            return instance;
        }

        int   score = 0;
        int   wave = 1;
        int   lives = 3;
        bool  gameOver = false;
        bool  victory = false;

        void Reset()
        {
            score = 0;
            wave = 1;
            lives = 3;
            gameOver = false;
            victory = false;
        }
    };

}