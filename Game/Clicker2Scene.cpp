#include "Clicker2Scene.h"
#include "Clicker2Logic.h"
#include "Engine.h"
#include "Modules/AssetsModule.h"
#include "Modules/WindowModule.h"
#include "Components/SpriteRenderer.h"
#include <iostream>

namespace Clicker2 {

    Clicker2Scene::Clicker2Scene() : Scene("Clicker2") {
        auto* mm = Engine::GetInstance()->GetModuleManager();
        auto* assets = mm->GetModule<AssetsModule>();
        auto* win = mm->GetModule<WindowModule>();

        if (win) {
            win->SetSize(Maths::Vector2u(700, 700));
            win->SetTitle("Sky Iron Clicker 2");

            if (sf::RenderWindow* sfWin = win->GetWindow()) {
                sfWin->setView(sf::View(sf::FloatRect({ 0.f, 0.f }, { 700.f, 700.f })));
            }
        }

        // Création des objets au démarrage
        GameObject* clickTarget = CreateGameObject("MainClicker");
        clickTarget->SetPosition(Maths::Vector2f(350.0f, 350.0f));

        if (assets) {
            Texture* tex = assets->GetAsset<Texture>("tileYellow_71.png");
            if (!tex) tex = assets->LoadAsset<Texture>("tileYellow_71.png");

            if (tex) {
                clickTarget->CreateComponent<SpriteRenderer>(tex);
            }
        }

        clickTarget->CreateComponent<Clicker2Logic>();
        std::cout << "[Clicker2] Scene initialisee dans le constructeur." << std::endl;
    }

    void Clicker2Scene::Update(const float _delta_time) {

        Scene::Update(_delta_time);

        // Maintien de la vue
        auto* winMod = Engine::GetInstance()->GetModuleManager()->GetModule<WindowModule>();
        if (winMod && winMod->GetWindow()) {
            winMod->GetWindow()->setView(sf::View(sf::FloatRect({ 0.f, 0.f }, { 700.f, 700.f })));
        }
    }
}