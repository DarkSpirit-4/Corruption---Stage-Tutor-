#include "BH2_Enemy.h"
#include "Core/GameObject.h"
#include "Engine.h"
#include "Modules/SceneModule.h"
#include "Core/Scene.h"

namespace BulletHell2 {

    void BH2_Enemy::Update(float _deltaTime)
    {
        GameObject* owner = GetOwner();
        if (!owner) return;

        Maths::Vector2f pos = owner->GetPosition();
        pos.x += direction.x * speed * _deltaTime;
        pos.y += direction.y * speed * _deltaTime;
        owner->SetPosition(pos);

        if (pos.x < -150 || pos.x > 950 || pos.y < -150 || pos.y > 950)
        {
            auto* sm = Engine::GetInstance()->GetModuleManager()->GetModule<SceneModule>();
            if (sm)
            {
                Scene* scene = sm->GetSceneByName("BulletHell2");
                if (scene)
                {
                    owner->MarkForDeletion();
                    return;
                }
            }
            owner->Destroy();
        }
    }

} // namespace BulletHell2
