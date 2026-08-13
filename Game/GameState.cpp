#include "GameState.h"

#include "Core/GameObject.h"
#include "Core/Scene.h"
#include "Health.h"
#include "Boss.h"
#include "ZoneManager.h"
#include "Modules/SceneModule.h"
#include "Modules/AudioModule.h"
#include "Engine.h"
#include "ModuleManager.h"

#include "GameOverScene.h"
#include "VictoryScene.h"

void GameState::Update(const float _delta_time)
{
    if (triggered)
        return;

    GameObject* owner = GetOwner();
    if (!owner)
        return;

    Scene* scene = owner->GetScene();
    if (!scene)
        return;

    // Défaite : le joueur est mort
    if (GameObject* player_object = scene->FindGameObject("Player"))
    {
        if (auto* health = player_object->GetComponent<Health>())
        {
            if (health->IsDead())
            {
                triggered = true;

                if (AudioModule* audio = Engine::GetInstance()->GetModuleManager()->GetModule<AudioModule>())
                {
                    audio->StopMusic();
                }

                Engine::GetInstance()->GetModuleManager()->GetModule<SceneModule>()->SetScene<GameOverScene>();
                return;
            }
        }
    }

    // Victoire : le boss a été vaincu
    if (Boss::HasBeenDefeated)
    {
        triggered = true;

        if (AudioModule* audio = Engine::GetInstance()->GetModuleManager()->GetModule<AudioModule>())
        {
            audio->StopMusic();
        }

        Engine::GetInstance()->GetModuleManager()->GetModule<SceneModule>()->SetScene<VictoryScene>();
        return;
    }
}