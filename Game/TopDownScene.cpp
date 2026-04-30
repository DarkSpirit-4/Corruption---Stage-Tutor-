#include "TopDownScene.h"
#include "TDSPlayer.h"
#include "TDSWaveManager.h"
#include "TDSCollision.h"
#include "TDSHUD.h"
#include "TDSGameState.h"
#include "SpawnQueue.h"
#include "Engine.h"
#include "ModuleManager.h"
#include "Modules/AssetsModule.h"
#include "Modules/SceneModule.h"
#include "Assets/Texture.h"
#include "Components/RectangleShapeRenderer.h"

namespace TopDown {

    TopDownScene::TopDownScene() : Scene("TopDownScene")
    {
        TDSGameState::Get().Reset();

        // Fond
        GameObject* bg = CreateGameObject("Background");
        bg->SetPosition({ 0.f, 0.f });
        bg->SetScale({ 1000.f, 600.f });
        auto* bgRect = bg->CreateComponent<RectangleShapeRenderer>();
        bgRect->SetColor(sf::Color(20, 28, 20));

        // Grille décorative (lignes de sol)
        for (int i = 0; i < 10; i++)
        {
            GameObject* line = CreateGameObject("GridH_" + std::to_string(i));
            line->SetPosition({ 0.f, i * 60.f + 40.f });
            line->SetScale({ 1000.f, 1.f });
            auto* r = line->CreateComponent<RectangleShapeRenderer>();
            r->SetColor(sf::Color(40, 55, 40, 80));
        }
        for (int i = 0; i < 17; i++)
        {
            GameObject* line = CreateGameObject("GridV_" + std::to_string(i));
            line->SetPosition({ i * 60.f, 40.f });
            line->SetScale({ 1.f, 560.f });
            auto* r = line->CreateComponent<RectangleShapeRenderer>();
            r->SetColor(sf::Color(40, 55, 40, 80));
        }

        // Chargement texture joueur
        auto* assets = Engine::GetInstance()->GetModuleManager()->GetModule<AssetsModule>();
        Texture* pTex = assets->LoadAsset<Texture>("player.png");

        // Joueur
        GameObject* playerObj = CreateGameObject("Player");
        playerObj->SetPosition({ 500.f, 450.f });
        auto* player = playerObj->CreateComponent<TDSPlayer>();
        player->texture = pTex;

        // WaveManager
        GameObject* waveObj = CreateGameObject("WaveManager");
        waveObj->CreateComponent<TDSWaveManager>();

        // Collision
        GameObject* collObj = CreateGameObject("Collision");
        collObj->CreateComponent<TDSCollision>();

        // HUD
        GameObject* hudObj = CreateGameObject("HUD");
        hudObj->CreateComponent<TDSHUD>();

        // Flush SpawnQueue
        Engine::GetInstance()
            ->GetModuleManager()
            ->GetModule<SceneModule>()
            ->onPresent = []() { TowerDefence::SpawnQueue::Get().Flush(); };
    }

}