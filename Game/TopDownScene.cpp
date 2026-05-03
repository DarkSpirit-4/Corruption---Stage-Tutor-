#include "TopDownScene.h"
#include "TDSPlayer.h"
#include "TDSWaveManager.h"
#include "TDSCollision.h"
#include "TDSHUD.h"
#include "TDSGameState.h"
#include "TDSParticle.h"
#include "SpawnQueue.h"
#include "TDSMap.h"
#include "Engine.h"
#include "ModuleManager.h"
#include "Modules/AssetsModule.h"
#include "Modules/WindowModule.h"
#include "Assets/Texture.h"
#include <cmath>
#include <cstdlib>

namespace TopDown {

    TopDownScene::TopDownScene() : Scene("TopDownScene")
    {
        auto* mm = Engine::GetInstance()->GetModuleManager();
        auto* assets = mm->GetModule<AssetsModule>();
        auto* win = mm->GetModule<WindowModule>();

        m_camera.setSize({ 1000.f, 650.f });
        if (win) win->SetTitle("Top Down Shooter");

        TDSGameState::Get().Reset();

        // Map
        auto* mapComp = CreateGameObject("Map")->CreateComponent<TDSMap>();

        // Textures joueur et balle
        auto* pTex = assets ? assets->LoadAsset<Texture>("hitman1_gun.png") : nullptr;
        auto* bTex = assets ? assets->LoadAsset<Texture>("cannonBall.png") : nullptr;

        // Joueur
        auto* pObj = CreateGameObject("Player");
        auto* player = pObj->CreateComponent<TDSPlayer>();
        player->mapRef = mapComp;
        player->texture = pTex;
        player->bulletTex = bTex;   // ← sprite balle
        pObj->SetPosition(Maths::Vector2f(850.f, 1050.f));

        // Systèmes
        CreateGameObject("WaveManager")->CreateComponent<TDSWaveManager>();
        CreateGameObject("Collision")->CreateComponent<TDSCollision>();
        CreateGameObject("HUD")->CreateComponent<TDSHUD>();
        CreateGameObject("Particles")->CreateComponent<TDSParticleSystem>();
    }

    void TopDownScene::Update(const float dt) const
    {
        Scene::Update(dt);

        // Caméra suit le joueur
        GameObject* player = FindGameObject("Player");
        if (player)
            m_camera.setCenter({ player->GetPosition().x, player->GetPosition().y });

        // Shake de caméra
        auto& gs = TDSGameState::Get();
        if (gs.cameraShake > 0.f)
        {
            gs.cameraShake -= dt;
            float intensity = gs.cameraShake * 12.f;
            float ox = ((std::rand() % 200) - 100) / 100.f * intensity;
            float oy = ((std::rand() % 200) - 100) / 100.f * intensity;
            m_camera.setCenter({
                m_camera.getCenter().x + ox,
                m_camera.getCenter().y + oy
                });
        }
    }

    void TopDownScene::Render(sf::RenderWindow* _window) const
    {
        if (!_window) return;
        _window->setView(m_camera);
        Scene::Render(_window);
    }

}