#pragma once
#include "Core/Component.h"
#include "Maths/Vector2.h"

namespace TowerDefense2 {
    enum class EnemyType { SCOUT, TANK, BOSS, PLANE };

    class EnemyT : public Component {
    public:
        void Awake() override;
        void Update(float _dt) override;
        void SetStats(float _speed, int _hp, EnemyType _type);
        void TakeDamage(int _amount);
        EnemyType GetType() const { return m_type; }

    private:
        void FindNextWaypoint();
        float m_speed = 100.0f;
        int m_hp = 10;
        EnemyType m_type = EnemyType::SCOUT;
        Maths::Vector2f m_targetPos;
        Maths::Vector2f m_lastGridPos;
    };
}