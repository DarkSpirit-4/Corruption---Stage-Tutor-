#include "TurretT.h"
#include "EnemyT.h"
#include "Engine.h"
#include "Core/GameObject.h"
#include "Core/Scene.h"
#include <iostream>
#include <cmath>

namespace TowerDefense2 {

    void TurretT::SetType(TurretType _type) {
        m_type = _type;
        m_timer = 0.0f;

        if (m_type == TurretType::ANTI_TANK) {
            m_range = 350.0f;
            m_fireRate = 0.5f;
            std::cout << "[Turret] Type Anti-Air configure." << std::endl;
        }
        else {
            m_range = 200.0f;
            m_fireRate = 1.0f;
            std::cout << "[Turret] Type Basique configure." << std::endl;
        }
    }

    void TurretT::Update(const float _dt) {
        m_timer += _dt;
        if (m_timer < m_fireRate) return;

        Scene* currentScene = GetOwner()->GetScene();
        if (!currentScene) return;

        const Maths::Vector2f myPos = GetOwner()->GetPosition();
        const float rangeSq = m_range * m_range;

        for (auto& objPtr : currentScene->GetGameObjects()) {
            if (!objPtr) continue;

            EnemyT* enemy = objPtr->GetComponent<EnemyT>();
            if (!enemy) continue;

            // --- FILTRES DE CIBLAGE ---
            // ANTI_TANK (AA) : vise uniquement les PLANE
            if (m_type == TurretType::ANTI_TANK && enemy->GetType() != EnemyType::PLANE) continue;
            // BASIC : ignore les PLANE
            if (m_type == TurretType::BASIC && enemy->GetType() == EnemyType::PLANE) continue;

            // --- DISTANCE (comparaison sur carré pour éviter sqrt) ---
            const Maths::Vector2f diff = objPtr->GetPosition() - myPos;
            const float distSq = diff.x * diff.x + diff.y * diff.y;

            if (distSq <= rangeSq) {
                enemy->TakeDamage(1);
                m_timer = 0.0f;
                std::cout << "[Turret] Tir sur ennemi type "
                    << static_cast<int>(enemy->GetType()) << std::endl;
                return; // Une seule cible par cycle
            }
        }
    }

} // namespace TowerDefense2