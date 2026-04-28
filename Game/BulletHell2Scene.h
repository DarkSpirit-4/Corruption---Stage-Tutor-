#pragma once
#include "Core/Scene.h"
#include "Core/GameObject.h"
#include "Engine.h"
#include "Modules/AssetsModule.h"
#include "Components/SpriteRenderer.h"
#include "Components/SquareCollider.h"
#include "Assets/Texture.h"

#include "BH2_Player.h"
#include "BH2_Shooter.h"
#include "BH2_Health.h"
#include "BH2_GameManager.h"
#include "BH2_AsteroidSpawner.h"

namespace BulletHell2 {

    class BulletHell2Scene final : public Scene
    {
    public:
        BulletHell2Scene() : Scene("BulletHell2")
        {
            // GameManager (gestion des phases)
            GameObject* manager = CreateGameObject("GameManager");
            manager->CreateComponent<BH2_GameManager>();

            // Spawner initial : astéroïdes phase 1
            GameObject* spawner = CreateGameObject("Spawner");
            spawner->CreateComponent<BH2_AsteroidSpawner>();

            // Joueur
            GameObject* player = CreateGameObject("Player");
            player->SetPosition(Maths::Vector2f(400.f, 600.f));
            player->SetScale(Maths::Vector2f(0.7f, 0.7f));

            auto* playerCol = player->CreateComponent<SquareCollider>();
            if (playerCol) {
                playerCol->SetWidth(40.0f);
                playerCol->SetHeight(40.0f);
            }

            player->CreateComponent<BH2_Player>();
            player->CreateComponent<BH2_Shooter>();

            auto* hp = player->CreateComponent<BH2_Health>();
            if (hp) hp->currentHealth = 10;

            // Texture joueur
            AssetsModule* assets = Engine::GetInstance()
                ->GetModuleManager()
                ->GetModule<AssetsModule>();
            if (assets)
            {
                Texture* playerTexture = assets->LoadAsset<Texture>("enemyRed5.png");
                if (playerTexture)
                    player->CreateComponent<SpriteRenderer>(playerTexture);
            }
        }
    };

}
