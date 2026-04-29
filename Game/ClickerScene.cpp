#include "ClickerScene.h"
#include "ClickerComponent.h"
#include "ClickerHUD.h"
#include "AutoClickerComponent.h"
#include "Core/GameObject.h"

namespace Clicker {

    ClickerScene::ClickerScene() : Scene("ClickerScene")
    {
        // Objet principal cliquable (grand cercle au centre)
        GameObject* cookieObj = CreateGameObject("Cookie");
        cookieObj->SetPosition(Maths::Vector2f(500.f, 300.f));
        auto* clicker = cookieObj->CreateComponent<ClickerComponent>();

        // Auto-clicker (composant séparé qui clique automatiquement)
        GameObject* autoObj = CreateGameObject("AutoClicker");
        auto* autoClicker = autoObj->CreateComponent<AutoClickerComponent>();
        autoClicker->clickerRef = clicker;

        // HUD
        GameObject* hudObj = CreateGameObject("ClickerHUD");
        hudObj->CreateComponent<ClickerHUD>();
    }
}