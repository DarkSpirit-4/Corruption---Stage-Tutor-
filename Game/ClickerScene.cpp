#include "ClickerScene.h"
#include "ClickerComponent.h"
#include "ClickerHUD.h"
#include "AutoClickerComponent.h"
#include "Core/GameObject.h"

namespace Clicker {

    ClickerScene::ClickerScene() : Scene("ClickerScene")
    {
        GameObject* cookieObj = CreateGameObject("Cookie");
        cookieObj->SetPosition(Maths::Vector2f(500.f, 300.f));
        auto* clicker = cookieObj->CreateComponent<ClickerComponent>();

        GameObject* autoObj = CreateGameObject("AutoClicker");
        auto* autoClicker = autoObj->CreateComponent<AutoClickerComponent>();
        autoClicker->clickerRef = clicker;

        GameObject* hudObj = CreateGameObject("ClickerHUD");
        hudObj->CreateComponent<ClickerHUD>();
    }
}