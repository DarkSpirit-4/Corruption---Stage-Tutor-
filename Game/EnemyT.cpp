#include "EnemyT.h"
#include "MapData.h"
#include "BaseT.h"
#include "TD2GameState.h"
#include "Engine.h"
#include "Core/GameObject.h"
#include "Core/Scene.h"
#include <cmath>
#include <iostream>
#include <SFML/Graphics.hpp>

namespace TowerDefense2 {

    void EnemyT::Awake() {

        TD2GameState::Get().enemiesAlive++;

        m_targetPos = GetOwner()->GetPosition();
        m_lastGridPos = Maths::Vector2f(-1.f, -1.f);
        FindNextWaypoint();
    }

    void EnemyT::Update(const float _dt) {
        if (GetOwner()->IsMarkedForDeletion()) return;

        if (m_targetPos.x == 0.f && m_targetPos.y == 0.f) {
            m_targetPos = GetOwner()->GetPosition();
            m_lastGridPos = Maths::Vector2f(-1.f, -1.f);
            FindNextWaypoint();
        }

        Maths::Vector2f currentPos = GetOwner()->GetPosition();
        Maths::Vector2f direction = m_targetPos - currentPos;
        float distance = std::sqrt((direction.x * direction.x) + (direction.y * direction.y));

        if (distance > 2.0f) {
            float angleDeg = std::atan2(direction.y, direction.x) * (180.0f / 3.14159265f);
            GetOwner()->SetRotation(sf::degrees(angleDeg));

            Maths::Vector2f velocity = (direction / distance) * m_speed * _dt;
            GetOwner()->SetPosition(currentPos + velocity);
        }
        else {
            FindNextWaypoint();
        }
    }

    void EnemyT::FindNextWaypoint() {
        Maths::Vector2f ownerPos = GetOwner()->GetPosition();
        int gx = static_cast<int>(ownerPos.x / MapData::TILE_SIZE);
        int gy = static_cast<int>(ownerPos.y / MapData::TILE_SIZE);

        if (gx < 0 || gx >= MapData::WIDTH || gy < 0 || gy >= MapData::HEIGHT) return;

        if (MapData::level1[gy][gx] == 2) {
            Scene* currentScene = GetOwner()->GetScene();
            if (currentScene) {
                GameObject* baseObj = currentScene->FindGameObject("Base");
                if (baseObj) {
                    if (BaseT* base = baseObj->GetComponent<BaseT>()) {
                        base->TakeDamage(1);
                    }
                }
            }

            TD2GameState::Get().enemiesAlive--;
            GetOwner()->MarkForDeletion();
            return;
        }

        int dx[] = { 1, 0, 0, -1 };
        int dy[] = { 0, 1, -1, 0 };
        float centerOffset = MapData::TILE_SIZE * 0.5f;

        for (int i = 0; i < 4; i++) {
            int nx = gx + dx[i];
            int ny = gy + dy[i];

            if (nx >= 0 && nx < MapData::WIDTH && ny >= 0 && ny < MapData::HEIGHT) {
                if (MapData::level1[ny][nx] >= 1 && MapData::level1[ny][nx] < 9) {
                    Maths::Vector2f neighbor(static_cast<float>(nx), static_cast<float>(ny));
                    if (neighbor != m_lastGridPos) {
                        m_targetPos.x = nx * MapData::TILE_SIZE + centerOffset;
                        m_targetPos.y = ny * MapData::TILE_SIZE + centerOffset;
                        m_lastGridPos = Maths::Vector2f(static_cast<float>(gx), static_cast<float>(gy));
                        return;
                    }
                }
            }
        }
    }

    void EnemyT::TakeDamage(int _amount) {
        if (GetOwner()->IsMarkedForDeletion()) return;
        m_hp -= _amount;
        if (m_hp <= 0) {
            TD2GameState::Get().money += 20;

            TD2GameState::Get().enemiesAlive--;
            GetOwner()->MarkForDeletion();
        }
    }

    void EnemyT::SetStats(float _s, int _h, EnemyType _t) {
        m_speed = _s;
        m_hp = _h;
        m_type = _t;
    }

}