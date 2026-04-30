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
#include "Modules/WindowModule.h"
#include "Assets/Texture.h"
#include "Components/RectangleShapeRenderer.h"
#include <iostream>

namespace TopDown {

    TopDownScene::TopDownScene() : Scene("TopDownScene") {
        auto* mm = Engine::GetInstance()->GetModuleManager();
        auto* assets = mm->GetModule<AssetsModule>();
        auto* win = mm->GetModule<WindowModule>();

        if (win) {
            win->SetSize(Maths::Vector2u(1000, 600));
            if (sf::RenderWindow* sfWin = win->GetWindow()) {
                sfWin->setView(sf::View(sf::FloatRect({ 0.f, 0.f }, { 1000.f, 600.f })));
            }
        }

        TDSGameState::Get().Reset();

        // Décoration
        GameObject* bg = CreateGameObject("Background");
        bg->SetScale({ 1000.f, 600.f });
        bg->CreateComponent<RectangleShapeRenderer>()->SetColor(sf::Color(20, 28, 20));

        // Joueur
        Texture* pTex = (assets) ? assets->LoadAsset<Texture>("player.png") : nullptr;
        GameObject* playerObj = CreateGameObject("Player");
        playerObj->SetPosition({ 500.f, 300.f });
        auto* player = playerObj->CreateComponent<TDSPlayer>();
        if (pTex) player->texture = pTex;

        CreateGameObject("WaveManager")->CreateComponent<TDSWaveManager>();
        CreateGameObject("Collision")->CreateComponent<TDSCollision>();
        //CreateGameObject("HUD")->CreateComponent<TDSHUD>();

    }

    void TopDownScene::Update(const float _delta_time) {
        TowerDefence::SpawnQueue::Get().Flush();

        Scene::Update(_delta_time);

        auto* winMod = Engine::GetInstance()->GetModuleManager()->GetModule<WindowModule>();
        if (winMod && winMod->GetWindow()) {
            winMod->GetWindow()->setView(sf::View(sf::FloatRect({ 0.f, 0.f }, { 1000.f, 600.f })));
        }
    }
}