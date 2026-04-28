#include "BH2_EnemyShooter.h"
#include "BH2_Bullet.h"
#include "Core/GameObject.h"
#include "Engine.h"
#include "Modules/SceneModule.h"
#include "Components/RectangleShapeRenderer.h"
#include "Components/SquareCollider.h"

namespace BulletHell2 {

    void BH2_EnemyShooter::Update(float deltaTime)
    {
        timer += deltaTime;
        float currentDelay = (shotsFired < maxShots) ? burstRate : cooldownRate;

        if (timer >= currentDelay)
        {
            if (shotsFired < maxShots)
            {
                auto* sm = Engine::GetInstance()->GetModuleManager()->GetModule<SceneModule>();
                if (!sm) return;
                Scene* scene = sm->GetSceneByName("BulletHell2");
                if (!scene) return;

                // Viser le joueur
                GameObject* player = scene->FindGameObject("Player");
                Maths::Vector2f fireDir(0.0f, 1.0f);
                if (player)
                {
                    Maths::Vector2f playerPos = player->GetPosition();
                    Maths::Vector2f myPos = GetOwner()->GetPosition();
                    fireDir = playerPos - myPos;
                    float distance = fireDir.Magnitude();
                    if (distance > 0.1f) fireDir = fireDir / distance;
                }

                GameObject* bullet = scene->CreateGameObject("EnemyBullet");
                if (bullet)
                {
                    bullet->SetPosition(GetOwner()->GetPosition());
                    auto* b = bullet->CreateComponent<BH2_Bullet>();
                    if (b) {
                        b->direction = fireDir;
                        b->speed = 250.0f;
                        b->isEnemy = true;
                    }
                    auto* rend = bullet->CreateComponent<RectangleShapeRenderer>();
                    if (rend) {
                        rend->SetColor(sf::Color::Cyan);
                        rend->SetSize(Maths::Vector2f(8.f, 8.f));
                    }
                    auto* col = bullet->CreateComponent<SquareCollider>();
                    if (col) {
                        col->SetWidth(8.0f);
                        col->SetHeight(8.0f);
                    }
                }
                shotsFired++;
            }
            else
            {
                shotsFired = 0;
            }
            timer = 0.0f;
        }
    }

} // namespace BulletHell2
