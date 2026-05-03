#include "ClickerScene.h"
#include "ClickerComponent.h"
#include "ClickerHUD.h"
#include "Core/GameObject.h"
#include "Engine.h"
#include "ModuleManager.h"
#include "Modules/AssetsModule.h"
#include "Assets/Texture.h"

namespace Clicker {

    ClickerScene::ClickerScene() : Scene("ClickerScene")
    {
        auto* assets = Engine::GetInstance()->GetModuleManager()
            ->GetModule<AssetsModule>();

        auto* cookieObj = CreateGameObject("Cookie");
        cookieObj->SetPosition({ 500.f, 325.f });
        auto* clicker = cookieObj->CreateComponent<ClickerComponent>();

        if (assets)
        {
            clicker->targetTexture = assets->LoadAsset<Texture>("clk_target.png");
            clicker->coinTexture = assets->LoadAsset<Texture>("clk_coin.png");
        }

        CreateGameObject("ClickerHUD")->CreateComponent<ClickerHUD>();
    }
}