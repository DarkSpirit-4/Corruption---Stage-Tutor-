#pragma once
#include "Core/Component.h"
#include "TD2GameState.h"

namespace TowerDefense2 {
    class BaseT : public Component {
    public:
        BaseT() = default;
        virtual ~BaseT() = default;

        void Awake() override;

        void TakeDamage(int _amount);

        int GetHP() const { return TD2GameState::Get().baseHP; }
    };
}