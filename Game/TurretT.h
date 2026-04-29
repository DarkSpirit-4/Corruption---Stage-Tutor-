#pragma once
#include "Core/Component.h"

namespace TowerDefense2 {
    enum class TurretType { BASIC, ANTI_TANK };

    class TurretT : public Component {
    public:
        void Update(float _dt) override;
        void SetType(TurretType _type);
    private:
        TurretType m_type = TurretType::BASIC;
        float m_range = 200.0f;
        float m_fireRate = 1.0f;
        float m_timer = 0.0f;
    };
}