#include "TurretT.h"
#include "EnemyT.h"
#include "BulletT.h"
#include "Engine.h"
#include "Core/GameObject.h"
#include "Core/Scene.h"
#include "Components/SpriteRenderer.h"
#include "Modules/AssetsModule.h"
#include <iostream>
#include <cmath>

namespace TowerDefense2 {

    void TurretT::SetType(TurretType _type) {
        m_type = _type;
        m_timer = 0.0f;

        if (m_type == TurretType::ANTI_AIR) {
            m_range = 350.0f;
            m_fireRate = 0.5f;
        }
        else {
            m_range = 200.0f;
            m_fireRate = 1.0f;
        }
    }

    void TurretT::Update(const float _dt) {
        m_timer += _dt;

        GameObject* owner = GetOwner();
        if (!owner) return;

        Scene* scene = owner->GetScene();
        if (!scene) return;

        const Maths::Vector2f myPos = owner->GetPosition();
        const float rangeSq = m_range * m_range;

        GameObject* target = nullptr;

        for (const auto& objPtr : scene->GetGameObjects()) {

            GameObject* obj = objPtr.get();

            if (!obj || obj->IsMarkedForDeletion())
                continue;

            EnemyT* enemy = obj->GetComponent<EnemyT>();
            if (!enemy)
                continue;

            if (m_type == TurretType::ANTI_AIR &&
                enemy->GetType() != EnemyType::PLANE)
                continue;

            if (m_type == TurretType::BASIC &&
                enemy->GetType() == EnemyType::PLANE)
                continue;

            Maths::Vector2f diff = obj->GetPosition() - myPos;
            float distSq = diff.x * diff.x + diff.y * diff.y;

            if (distSq <= rangeSq) {
                target = obj;

                float angleRad = std::atan2(diff.y, diff.x);
                owner->SetRotation(sf::degrees(angleRad * 180.f / 3.14159265f + 90.f));

                break;
            }
        }

        if (target && m_timer >= m_fireRate) {
            SpawnBullet(target);
            m_timer = 0.0f;
        }
    }

    void TurretT::SpawnBullet(GameObject* targetObj) {
        GameObject* owner = GetOwner();
        if (!owner || !targetObj) return;

        Scene* scene = owner->GetScene();
        if (!scene) return;

        GameObject* bullet = scene->CreateGameObject("Bullet");
        if (!bullet) return;

        bullet->SetPosition(owner->GetPosition());
        bullet->SetScale({ 0.5f, 0.5f });

        auto* assets = Engine::GetInstance()
            ->GetModuleManager()
            ->GetModule<AssetsModule>();

        Texture* tex = nullptr;

        if (m_type == TurretType::ANTI_AIR) {
            tex = assets->LoadAsset<Texture>("towerDefense_tile251.png");
        }
        else {
            tex = assets->LoadAsset<Texture>("cannonBall.png");
        }

        if (tex) {
            bullet->CreateComponent<SpriteRenderer>(tex);
        }
        else {
            std::cout << "[ERROR] Bullet texture not found\n";
        }

        BulletT* logic = bullet->CreateComponent<BulletT>();
        if (logic) {
            logic->Initialize(targetObj, 1, 600.f);
        }

        std::cout << "[Turret] Bullet spawned ("
            << (m_type == TurretType::ANTI_AIR ? "ANTI_TANK" : "BASIC")
            << ")\n";
    }
}