#include "EnemyT.h"
#include "MapData.h"
#include "BaseT.h"
#include "Engine.h"
#include "Modules/SceneModule.h"
#include "Core/GameObject.h"
#include "Core/Scene.h"
#include <cmath>

namespace TowerDefense2 {
    void EnemyT::Awake() {
        m_targetPos = GetOwner()->GetPosition();
        m_lastGridPos = Maths::Vector2f(-1.f, -1.f);
        FindNextWaypoint();
    }

    void EnemyT::Update(const float _dt) {
        if (m_targetPos.x == 0.f && m_targetPos.y == 0.f) {
            m_targetPos = GetOwner()->GetPosition();
            m_lastGridPos = Maths::Vector2f(-1.f, -1.f);
            FindNextWaypoint();
        }

        Maths::Vector2f pos = GetOwner()->GetPosition();
        Maths::Vector2f dir = m_targetPos - pos;

        float dist = std::sqrt(dir.x * dir.x + dir.y * dir.y);

        if (dist > 2.0f) {
            GetOwner()->SetPosition(pos + (dir / dist) * m_speed * _dt);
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

        // ARRIVÉE À LA BASE
        if (MapData::level1[gy][gx] == 2) {
            Scene* currentScene = GetOwner()->GetScene();
            if (currentScene) {
                GameObject* baseObj = currentScene->FindGameObject("Base");
                if (baseObj) {
                    if (BaseT* base = baseObj->GetComponent<BaseT>()) {
                        base->TakeDamage(1);
                    }
                }
                currentScene->DestroyGameObject(GetOwner());
            }
            return;
        }

        // NAVIGATION
        int dx[] = { 1, 0, 0, -1 };
        int dy[] = { 0, 1, -1, 0 };
        float offset = MapData::TILE_SIZE * 0.5f;

        for (int i = 0; i < 4; i++) {
            int nx = gx + dx[i], ny = gy + dy[i];
            if (nx >= 0 && nx < MapData::WIDTH && ny >= 0 && ny < MapData::HEIGHT) {
                Maths::Vector2f neighborGrid(static_cast<float>(nx), static_cast<float>(ny));

                if (MapData::level1[ny][nx] >= 1 && MapData::level1[ny][nx] < 9 && neighborGrid != m_lastGridPos) {
                    m_targetPos = Maths::Vector2f(nx * MapData::TILE_SIZE + offset, ny * MapData::TILE_SIZE + offset);
                    m_lastGridPos = Maths::Vector2f(static_cast<float>(gx), static_cast<float>(gy));
                    return;
                }
            }
        }
    }

    void EnemyT::TakeDamage(int _amount) {
        m_hp -= _amount;
        if (m_hp <= 0) {
            if (Scene* s = GetOwner()->GetScene()) {
                s->DestroyGameObject(GetOwner());
            }
        }
    }

    void EnemyT::SetStats(float _s, int _h, EnemyType _t) {
        m_speed = _s;
        m_hp = _h;
        m_type = _t;
    }
}