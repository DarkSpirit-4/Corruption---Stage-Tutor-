#include "BH2_Asteroid.h"
#include "BH2_Health.h"
#include "Core/GameObject.h"
#include "Components/SquareCollider.h"
#include "Engine.h"
#include "Modules/SceneModule.h"
#include "Core/Scene.h"

namespace BulletHell2 {

    void BH2_Asteroid::Update(float dt)
    {
        GameObject* owner = GetOwner();
        if (!owner) return;

        auto pos = owner->GetPosition();
        pos.y += speed * dt;
        owner->SetPosition(pos);

        auto* sm = Engine::GetInstance()->GetModuleManager()->GetModule<SceneModule>();
        if (!sm) return;
        Scene* scene = sm->GetSceneByName("BulletHell2");
        if (!scene) return;

        // Collision avec le joueur
        GameObject* player = scene->FindGameObject("Player");
        if (player)
        {
            auto* playerCol = player->GetComponent<SquareCollider>();
            auto* myCol = owner->GetComponent<SquareCollider>();
            if (playerCol && myCol && SquareCollider::IsColliding(*myCol, *playerCol))
            {
                auto* hp = player->GetComponent<BH2_Health>();
                if (hp) hp->TakeDamage(1);
                scene->DestroyGameObject(owner);
                return;
            }
        }

        if (pos.y > 1000.f)
        {
            scene->DestroyGameObject(owner);
        }
    }

} // namespace BulletHell2
