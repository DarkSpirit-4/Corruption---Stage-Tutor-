#include "BH2_GameManager.h"
#include "BH2_AsteroidSpawner.h"
#include "BH2_BulletHellSpawner.h"
#include "Engine.h"
#include "Modules/SceneModule.h"
#include "Core/Scene.h"
#include "Core/GameObject.h"
#include <iostream>

namespace BulletHell2 {

    void BH2_GameManager::Update(float dt)
    {
        timer += dt;

        if (currentPhase == BH2_GamePhase::Asteroids1 && timer >= 20.f)
            SwitchPhase(BH2_GamePhase::BulletHell1);
        else if (currentPhase == BH2_GamePhase::BulletHell1 && timer >= 20.f)
            SwitchPhase(BH2_GamePhase::Asteroids2);
        else if (currentPhase == BH2_GamePhase::Asteroids2 && timer >= 20.f)
            SwitchPhase(BH2_GamePhase::BulletHell2);
    }

    void BH2_GameManager::SwitchPhase(BH2_GamePhase newPhase)
    {
        currentPhase = newPhase;
        timer = 0.f;
        std::cout << "--- BH2 CHANGEMENT DE PHASE : " << static_cast<int>(newPhase) << " ---" << std::endl;

        SceneModule* sceneModule = Engine::GetInstance()->GetModuleManager()->GetModule<SceneModule>();
        if (!sceneModule) return;
        Scene* scene = sceneModule->GetSceneByName("BulletHell2");
        if (!scene) return;

        // Désactiver et détruire l'ancien spawner
        for (const auto& obj : scene->GetGameObjects())
        {
            if (obj->GetName() == "Spawner")
            {
                auto* astero = obj->GetComponent<BH2_AsteroidSpawner>();
                if (astero) astero->isEnabled = false;
                auto* bh = obj->GetComponent<BH2_BulletHellSpawner>();
                if (bh) bh->isEnabled = false;
                obj->SetName("OldSpawner");
                obj->Destroy();
            }
            // Nettoyer les astéroïdes lors du passage en phase BulletHell
            if (newPhase == BH2_GamePhase::BulletHell1 || newPhase == BH2_GamePhase::BulletHell2)
            {
                if (obj->GetName() == "Asteroid") obj->Destroy();
            }
        }

        // Créer le nouveau spawner
        GameObject* spawner = scene->CreateGameObject("Spawner");
        if (!spawner) return;

        if (newPhase == BH2_GamePhase::Asteroids1 || newPhase == BH2_GamePhase::Asteroids2)
        {
            auto* script = spawner->CreateComponent<BH2_AsteroidSpawner>();
            if (script) {
                script->isEnabled = true;
                script->canSpawnLaser = (newPhase == BH2_GamePhase::Asteroids2);
            }
        }
        else
        {
            auto* script = spawner->CreateComponent<BH2_BulletHellSpawner>();
            if (script) {
                script->isEnabled = true;
                script->canSpawnLaser = (newPhase == BH2_GamePhase::BulletHell2);
            }
        }
    }

} // namespace BulletHell2
