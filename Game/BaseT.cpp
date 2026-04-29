#include "BaseT.h"
#include <iostream>

namespace TowerDefense2 {
    void BaseT::Awake() {
        m_hp = 10;
        std::cout << "[Base] Structure operationnelle. PV: " << m_hp << std::endl;
    }

    void BaseT::TakeDamage(int _amount) {
        m_hp -= _amount;

        if (m_hp > 0) {
            std::cout << "[Base] Alerte ! PV restants : " << m_hp << std::endl;
        }
        else {
            m_hp = 0;
            std::cout << "[Base] CRITIQUE : Structure detruite. GAME OVER." << std::endl;
        }
    }
}