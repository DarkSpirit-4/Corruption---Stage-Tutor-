#pragma once
#include "TDSWeapon.h"

namespace TopDown {

    struct TDSGameState {

        static TDSGameState& Get() {

            static TDSGameState instance;
            return instance;
        }

        int   score = 0;
        int   wave = 1;
        int   lives = 5;
        bool  gameOver = false;
        bool  victory = false;

        // Arme courante
        TDSWeapon currentWeapon = TDSWeapon::MakePistol();
        bool      reloading = false;
        float     reloadTimer = 0.f;

        // Feedback
        float cameraShake = 0.f;   // durée restante du shake
        float screenFlash = 0.f;   // durée du flash rouge
        int   scoreMultiplier = 1;
        float multiplierTimer = 0.f;  // durée restante du x2

        void Reset()
        {
            score = 0;
            wave = 1;
            lives = 5;
            gameOver = false;
            victory = false;
            currentWeapon = TDSWeapon::MakePistol();
            reloading = false;
            reloadTimer = 0.f;
            cameraShake = 0.f;
            screenFlash = 0.f;
            scoreMultiplier = 1;
            multiplierTimer = 0.f;
        }

        void AddScore(int base)
        {
            score += base * scoreMultiplier;
        }

        void TriggerShake(float duration = 0.3f)
        {
            cameraShake = duration;
        }

        void TriggerFlash()
        {
            screenFlash = 0.4f;
        }
    };

}