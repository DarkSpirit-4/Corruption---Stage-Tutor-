#pragma once
#include "Core/Component.h"
#include "TurretT.h"

namespace TowerDefense2 {

    class PlacementComponent : public Component {
    public:
        void Update(float _dt) override;

    private:
        bool m_isHoldingTurret = false;
        TurretType m_selectedType = TurretType::BASIC;
    };

} // namespace TowerDefense2