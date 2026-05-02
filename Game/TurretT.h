#pragma once

#include "Core/Component.h"
#include "Maths/Vector2.h"
#include "Core/GameObject.h"

namespace TowerDefense2 {

    enum class TurretType {
        BASIC,
        ANTI_AIR
    };

    class TurretT : public Component {
    public:
        void SetType(TurretType _type);

        void Update(const float _dt) override;

    private:
        void SpawnBullet(GameObject* targetObj);

    private:
        TurretType m_type = TurretType::BASIC;

        float m_timer = 0.0f;
        float m_fireRate = 1.0f;

        float m_range = 200.0f;
    };

}