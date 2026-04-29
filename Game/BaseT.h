#pragma once
#include "Core/Component.h"

namespace TowerDefense2 {
    class BaseT : public Component {
    public:
        BaseT() = default;
        virtual ~BaseT() = default;

        void Awake() override;

        void TakeDamage(int _amount);

        int GetHP() const { return m_hp; }

    private:
        int m_hp = 10;
    };
}