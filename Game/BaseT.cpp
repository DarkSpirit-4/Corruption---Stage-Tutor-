#include "BaseT.h"
#include "TD2GameState.h"
#include <iostream>

namespace TowerDefense2 {

    void BaseT::Awake() {
        TD2GameState::Get().Reset();
        std::cout << "[Base] Structure operationnelle. PV: "
            << TD2GameState::Get().baseHP << std::endl;
    }

    void BaseT::TakeDamage(int _amount) {
        auto& gs = TD2GameState::Get();
        gs.baseHP -= _amount;

        if (gs.baseHP > 0) {
            std::cout << "[Base] Alerte ! PV restants : " << gs.baseHP << std::endl;
        }
        else {
            gs.baseHP = 0;
            gs.gameOver = true;
            std::cout << "[Base] CRITIQUE : Structure detruite. GAME OVER." << std::endl;
        }
    }

}
