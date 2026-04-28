#include "BH2_LaserTrap.h"
#include "BH2_Health.h"
#include "Core/GameObject.h"
#include "Components/RectangleShapeRenderer.h"
#include "Components/SquareCollider.h"
#include "Engine.h"
#include "Modules/SceneModule.h"
#include "Core/Scene.h"
#include <cmath>

namespace BulletHell2 {

    void BH2_LaserTrap::Update(float _deltaTime)
    {
        GameObject* owner = GetOwner();
        if (!owner) return;

        timer += _deltaTime;

        auto* renderer = owner->GetComponent<RectangleShapeRenderer>();
        if (!renderer) return;

        // Phase avertissement : clignotement rouge
        if (timer < warningDuration)
        {
            float sinVal = (std::sin(timer * 20.0f) * 0.5f) + 0.5f;
            int alpha = static_cast<int>(sinVal * 100.0f) + 20;
            renderer->SetColor(sf::Color(255, 0, 0, static_cast<unsigned char>(alpha)));
        }
        // Phase active : rouge plein
        else if (timer < (warningDuration + activeDuration))
        {
            if (!isDangerouslyActive)
            {
                isDangerouslyActive = true;
                renderer->SetColor(sf::Color::Red);
            }
        }

        // Collision uniquement en phase active
        if (isDangerouslyActive)
        {
            auto* sm = Engine::GetInstance()->GetModuleManager()->GetModule<SceneModule>();
            if (sm)
            {
                Scene* scene = sm->GetSceneByName("BulletHell2");
                if (scene)
                {
                    GameObject* player = scene->FindGameObject("Player");
                    if (player)
                    {
                        auto* pCol = player->GetComponent<SquareCollider>();
                        if (pCol)
                        {
                            Maths::Vector2f lPos = owner->GetPosition();
                            Maths::Vector2f lSize = renderer->GetSize();
                            Maths::Vector2f pPos = player->GetPosition();
                            float pW = pCol->GetWidth();
                            float pH = pCol->GetHeight();

                            bool overlapX = lPos.x < pPos.x + pW && lPos.x + lSize.x > pPos.x;
                            bool overlapY = lPos.y < pPos.y + pH && lPos.y + lSize.y > pPos.y;

                            if (overlapX && overlapY)
                            {
                                auto* hp = player->GetComponent<BH2_Health>();
                                if (hp) hp->TakeDamage(1);
                            }
                        }
                    }
                }
            }
        }

        // Destruction automatique après durée totale
        if (timer >= (warningDuration + activeDuration))
        {
            auto* sm = Engine::GetInstance()->GetModuleManager()->GetModule<SceneModule>();
            if (sm)
            {
                Scene* scene = sm->GetSceneByName("BulletHell2");
                if (scene)
                {
                    scene->DestroyGameObject(owner);
                    return;
                }
            }
            owner->Destroy();
        }
    }

} // namespace BulletHell2
