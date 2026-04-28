#include "BH2_Health.h"
#include "Core/GameObject.h"
#include "Engine.h"
#include "Modules/SceneModule.h"
#include "Core/Scene.h"
#include "Components/SpriteRenderer.h"
#include <iostream>

namespace BulletHell2 {

    void BH2_Health::Update(float _deltaTime)
    {
        if (isInvulnerable)
        {
            invulnerabilityTimer -= _deltaTime;

            // Clignotement : on alterne Enable/Disable du SpriteRenderer
            auto* renderer = GetOwner()->GetComponent<SpriteRenderer>();
            if (renderer)
            {
                if (static_cast<int>(invulnerabilityTimer * 10) % 2 == 0)
                    renderer->Disable();
                else
                    renderer->Enable();
            }

            if (invulnerabilityTimer <= 0.0f)
            {
                isInvulnerable = false;
                // S'assurer que le renderer est bien réactivé
                if (renderer) renderer->Enable();
            }
        }
    }

    void BH2_Health::TakeDamage(int _amount)
    {
        if (isInvulnerable) return;
        currentHealth -= _amount;
        std::cout << GetOwner()->GetName() << " blesse ! Vie : " << currentHealth << std::endl;

        if (currentHealth <= 0)
        {
            if (GetOwner()->GetName() == "Player")
            {
                std::cout << "GAME OVER" << std::endl;
                Engine::GetInstance()->RequestQuit();
            }
            else
            {
                auto* sm = Engine::GetInstance()->GetModuleManager()->GetModule<SceneModule>();
                if (sm)
                {
                    Scene* scene = sm->GetSceneByName("BulletHell2");
                    if (scene)
                    {
                        scene->DestroyGameObject(GetOwner());
                        return;
                    }
                }
                GetOwner()->Destroy();
            }
            return;
        }

        if (GetOwner()->GetName() == "Player")
        {
            isInvulnerable = true;
            invulnerabilityTimer = invulnerabilityDuration;
        }
    }

} // namespace BulletHell2
