#include "BH2_BulletHellSpawner.h"
#include "BH2_Bullet.h"
#include "BH2_Enemy.h"
#include "BH2_EnemyShooter.h"
#include "BH2_Health.h"
#include "BH2_LaserTrap.h"
#include "Engine.h"
#include "Modules/SceneModule.h"
#include "Modules/AssetsModule.h"
#include "Core/Scene.h"
#include "Core/GameObject.h"
#include "Components/SpriteRenderer.h"
#include "Components/RectangleShapeRenderer.h"
#include "Components/SquareCollider.h"
#include "Assets/Texture.h"
#include <cmath>
#include <cstdlib>

namespace BulletHell2 {

    void BH2_BulletHellSpawner::Update(float _deltaTime)
    {
        if (!isEnabled) return;

        bulletTimer += _deltaTime;
        enemyTimer += _deltaTime;
        laserTimer += _deltaTime;
        angleTimer += _deltaTime * 4.0f;

        if (bulletTimer >= bulletRate)
        {
            bulletTimer = 0.0f;
            SpawnRainBullet();
        }

        if (enemyTimer >= enemyRate)
        {
            enemyTimer = 0.0f;
            SpawnEnemy();
        }

        if (canSpawnLaser && laserTimer >= 6.0f)
        {
            laserTimer = 0.0f;
            auto* sm = Engine::GetInstance()->GetModuleManager()->GetModule<SceneModule>();
            if (!sm) return;
            Scene* scene = sm->GetSceneByName("BulletHell2");
            if (scene)
            {
                GameObject* laser = scene->CreateGameObject("LaserTrap");
                if (laser)
                {
                    float randomY = 100.f + static_cast<float>(rand() % 700);
                    laser->SetPosition(Maths::Vector2f(-100.f, randomY));
                    auto* rend = laser->CreateComponent<RectangleShapeRenderer>();
                    if (rend) {
                        rend->SetSize(Maths::Vector2f(2000.f, 50.f));
                        rend->SetColor(sf::Color(255, 0, 0, 0));
                    }
                    laser->CreateComponent<BH2_LaserTrap>();
                }
            }
        }
    }

    void BH2_BulletHellSpawner::SpawnRainBullet()
    {
        auto* sm = Engine::GetInstance()->GetModuleManager()->GetModule<SceneModule>();
        if (!sm) return;
        Scene* scene = sm->GetSceneByName("BulletHell2");
        if (!scene) return;

        GameObject* rain = scene->CreateGameObject("RainBullet");
        if (rain)
        {
            const float centerX = 400.0f;
            const float centerY = 400.0f;
            const float radius = 450.0f;
            const float rowWidth = 800.0f;

            float rowCenterX = centerX + std::cos(angleTimer) * radius;
            float rowCenterY = centerY + std::sin(angleTimer) * radius;
            float perpX = -std::sin(angleTimer);
            float perpY = std::cos(angleTimer);

            float randomOffset = ((static_cast<float>(rand() % 100) / 100.0f) - 0.5f) * rowWidth;
            float finalPosX = rowCenterX + perpX * randomOffset;
            float finalPosY = rowCenterY + perpY * randomOffset;

            rain->SetPosition(Maths::Vector2f(finalPosX, finalPosY));

            float diffX = centerX - finalPosX;
            float diffY = centerY - finalPosY;
            float mag = std::sqrt(diffX * diffX + diffY * diffY);
            Maths::Vector2f dir(0.f, 0.f);
            if (mag != 0) { dir.x = diffX / mag; dir.y = diffY / mag; }

            auto* b = rain->CreateComponent<BH2_Bullet>();
            if (b) { b->direction = dir; b->speed = 200.0f; b->isEnemy = true; }

            auto* renderer = rain->CreateComponent<RectangleShapeRenderer>();
            if (renderer) { renderer->SetSize(Maths::Vector2f(10.f, 10.f)); renderer->SetColor(sf::Color::Red); }

            auto* col = rain->CreateComponent<SquareCollider>();
            if (col) { col->SetWidth(10.f); col->SetHeight(10.f); }
        }
    }

    void BH2_BulletHellSpawner::SpawnEnemy()
    {
        auto* mm = Engine::GetInstance()->GetModuleManager();
        auto* sm = mm->GetModule<SceneModule>();
        auto* assets = mm->GetModule<AssetsModule>();
        Scene* scene = sm->GetSceneByName("BulletHell2");
        if (!scene) return;

        GameObject* enemyObj = scene->CreateGameObject("Enemy");
        if (enemyObj)
        {
            enemyObj->SetScale(Maths::Vector2f(0.3f, 0.3f));

            float startX = 0.f, startY = 0.f;
            Maths::Vector2f dir(0.f, 0.f);
            int side = rand() % 3;
            switch (side) {
            case 0: startX = static_cast<float>(rand() % 600); startY = -60.f;  dir = Maths::Vector2f(0.f, 1.f); break;
            case 1: startX = -60.f;  startY = static_cast<float>(rand() % 600); dir = Maths::Vector2f(1.f, 0.f); break;
            case 2: startX = 860.f;  startY = static_cast<float>(rand() % 600); dir = Maths::Vector2f(-1.f, 0.f); break;
            }
            enemyObj->SetPosition(Maths::Vector2f(startX, startY));

            if (assets)
            {
                Texture* tex = assets->LoadAsset<Texture>("spaceStation_029.png");
                if (tex)
                {
                    enemyObj->CreateComponent<SpriteRenderer>(tex);
                    auto* col = enemyObj->CreateComponent<SquareCollider>();
                    if (col) {
                        sf::Vector2u size = tex->GetTexture().getSize();
                        col->SetWidth(static_cast<float>(size.x) * 0.3f);
                        col->SetHeight(static_cast<float>(size.y) * 0.3f);
                    }
                }
            }

            auto* e = enemyObj->CreateComponent<BH2_Enemy>();
            if (e) { e->direction = dir; e->speed = 80.0f; }

            auto* hp = enemyObj->CreateComponent<BH2_Health>();
            if (hp) hp->currentHealth = 3;

            enemyObj->CreateComponent<BH2_EnemyShooter>();
        }
    }

} // namespace BulletHell2
