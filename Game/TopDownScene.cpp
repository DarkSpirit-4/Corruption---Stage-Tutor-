#include "TopDownScene.h"
#include "TDSPlayer.h"
#include "TDSWaveManager.h"
#include "TDSCollision.h"
#include "TDSGameState.h"
#include "SpawnQueue.h"
#include "TDSMap.h"
#include "Engine.h"
#include "ModuleManager.h"
#include "Modules/AssetsModule.h"
#include "Modules/WindowModule.h"
#include "Assets/Texture.h"

namespace TopDown {

    TopDownScene::TopDownScene() : Scene("TopDownScene") {
        auto* mm = Engine::GetInstance()->GetModuleManager();
        auto* assets = mm->GetModule<AssetsModule>();
        auto* win = mm->GetModule<WindowModule>();

        m_camera.setSize({ 1000.f, 650.f });

        if (win) {
            win->SetTitle("Top Down Shooter - Camera Fixed");
        }

        TDSGameState::Get().Reset();

        // Création de la Map
        GameObject* mapObj = CreateGameObject("Map");
        auto* mapComp = mapObj->CreateComponent<TDSMap>();

        // Création du Joueur
        Texture* pTex = (assets) ? assets->LoadAsset<Texture>("player.png") : nullptr;
        GameObject* playerObj = CreateGameObject("Player");
        auto* playerComp = playerObj->CreateComponent<TDSPlayer>();

        playerComp->mapRef = mapComp;
        if (pTex) playerComp->texture = pTex;

        playerObj->SetPosition({ 850.f, 1050.f });

        // Systèmes de jeu
        CreateGameObject("WaveManager")->CreateComponent<TDSWaveManager>();
        CreateGameObject("Collision")->CreateComponent<TDSCollision>();
    }

    void TopDownScene::Update(const float _delta_time) const {

        TowerDefence::SpawnQueue::Get().Flush();

        Scene::Update(_delta_time);

        GameObject* player = FindGameObject("Player");
        if (player) {
            m_camera.setCenter({ player->GetPosition().x, player->GetPosition().y });
        }
    }

    void TopDownScene::Render(sf::RenderWindow* _window) const {
        if (!_window) return;

        _window->setView(m_camera);

        Scene::Render(_window);

    }
}