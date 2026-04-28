#include "BH2_Bullet.h"
#include "BH2_Health.h"
#include "Components/SquareCollider.h"
#include "Core/GameObject.h"
#include "Engine.h"
#include "Modules/SceneModule.h"
#include "Core/Scene.h"

namespace BulletHell2 {

    void BH2_Bullet::Update(float deltaTime)
    {
        GameObject* owner = GetOwner();
        if (!owner) return;

        owner->SetPosition(owner->GetPosition() + (direction * speed * deltaTime));

        auto* sm = Engine::GetInstance()->GetModuleManager()->GetModule<SceneModule>();
        if (!sm) return;
        Scene* scene = sm->GetSceneByName("BulletHell2");
        if (!scene) return;

        auto* myCollider = owner->GetComponent<SquareCollider>();
        if (!myCollider) return;

        if (isEnemy)
        {
            GameObject* player = scene->FindGameObject("Player");
            if (player)
            {
                auto* playerCol = player->GetComponent<SquareCollider>();
                if (playerCol && SquareCollider::IsColliding(*myCollider, *playerCol))
                {
                    auto* h = player->GetComponent<BH2_Health>();
                    if (h) h->TakeDamage(1);
                    scene->DestroyGameObject(owner);
                    return;
                }
            }
        }
        else
        {
            for (const auto& obj : scene->GetGameObjects())
            {
                if (obj->GetName() != "Enemy" || obj.get() == owner) continue;
                auto* targetCol = obj->GetComponent<SquareCollider>();
                if (targetCol && SquareCollider::IsColliding(*myCollider, *targetCol))
                {
                    auto* h = obj->GetComponent<BH2_Health>();
                    if (h) h->TakeDamage(1);
                    scene->DestroyGameObject(owner);
                    return;
                }
            }
        }

        lifetime += deltaTime;
        if (lifetime > maxLifetime)
        {
            scene->DestroyGameObject(owner);
        }
    }

} // namespace BulletHell2
