#include "Clicker2Scene.h"
#include "Clicker2Logic.h"
#include "Clicker2HUD.h"
#include "Engine.h"
#include "Modules/WindowModule.h"
#include "Modules/AssetsModule.h"
#include "Components/SpriteRenderer.h"

namespace Clicker2 {

    Clicker2Scene::Clicker2Scene() : Scene("Clicker2") {
        auto* mm = Engine::GetInstance()->GetModuleManager();
        auto* win = mm->GetModule<WindowModule>();
        auto* assets = mm->GetModule<AssetsModule>();

        if (win) {
            win->SetSize(Maths::Vector2u(900, 700));
            m_uiView = sf::View(sf::FloatRect({ 0.f, 0.f }, { 900.f, 700.f }));
        }

        // Clicker
        GameObject* clickTarget = CreateGameObject("MainClicker");
        clickTarget->SetPosition(Maths::Vector2f(450.0f, 350.0f));

        if (assets) {
            Texture* tex = assets->GetAsset<Texture>("tileYellow_71.png");
            if (!tex) tex = assets->LoadAsset<Texture>("tileYellow_71.png");

            if (tex) {
                clickTarget->CreateComponent<SpriteRenderer>(tex);
            }
        }

        clickTarget->CreateComponent<Clicker2Logic>();

        // HUD
        GameObject* hudObj = CreateGameObject("HUD");
        hudObj->CreateComponent<Clicker2HUD>();
    }

    void Clicker2Scene::Update(float _delta_time) const {
        Scene::Update(_delta_time);

        auto* winMod = Engine::GetInstance()->GetModuleManager()->GetModule<WindowModule>();
        if (winMod && winMod->GetWindow()) {
            winMod->GetWindow()->setView(m_uiView);
        }
    }
}