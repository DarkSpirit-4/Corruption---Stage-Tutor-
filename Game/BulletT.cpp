#include "BulletT.h"
#include "EnemyT.h"
#include "Core/GameObject.h"
#include <cmath>
#include <iostream>

namespace TowerDefense2 {

    void BulletT::Initialize(GameObject* _target, int _damage, float _speed) {
        m_target = _target;
        m_damage = _damage;
        m_speed = _speed;
    }

    void BulletT::Update(float _dt) {
        GameObject* owner = GetOwner();
        if (!owner || !m_target) return;

        if (m_target->IsMarkedForDeletion()) {
            owner->MarkForDeletion();
            return;
        }

        Maths::Vector2f pos = owner->GetPosition();
        Maths::Vector2f targetPos = m_target->GetPosition();

        Maths::Vector2f diff = targetPos - pos;
        float dist = std::sqrt(diff.x * diff.x + diff.y * diff.y);

        if (dist < m_speed * _dt) {
            EnemyT* enemy = m_target->GetComponent<EnemyT>();
            if (enemy)
                enemy->TakeDamage(m_damage);

            owner->MarkForDeletion();
            return;
        }

		// Rotation et déplacement vers la cible
        if (dist > 0.001f) {
            Maths::Vector2f dir = { diff.x / dist, diff.y / dist };

            owner->SetPosition(pos + dir * m_speed * _dt);

            float angleRad = std::atan2(dir.y, dir.x);
            float angleDeg = angleRad * (180.f / 3.14159265f);

            owner->SetRotation(sf::degrees(angleDeg + 90.f));
        }
    }
}