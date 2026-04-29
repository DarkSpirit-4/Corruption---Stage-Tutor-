#include "TowerDefense2Scene.h"
#include "PlacementComponent.h"
#include "Engine.h"
#include "Modules/AssetsModule.h"
#include "Components/SpriteRenderer.h"
#include "MapRenderer.h"
#include "EnemySpawnerT.h"
#include "BaseT.h"
#include <iostream>

namespace TowerDefense2 {

    TowerDefense2Scene::TowerDefense2Scene() : Scene("TowerDefense2") {
        auto* assets = Engine::GetInstance()->GetModuleManager()->GetModule<AssetsModule>();

        CreateGameObject("Map")->CreateComponent<MapRenderer>();
        CreateGameObject("Spawner")->CreateComponent<EnemySpawnerT>();
        CreateGameObject("Base")->CreateComponent<BaseT>();

        // ? Placement géré par un composant, comme ButtonComponent
        CreateGameObject("PlacementManager")->CreateComponent<PlacementComponent>();

        if (assets) {
            auto createIcon = [&](const std::string& name, float x, const std::string& texPath, float scale = 1.0f) {
                GameObject* icon = CreateGameObject(name);
                icon->SetPosition(Maths::Vector2f(x, 700.f));
                icon->SetScale(Maths::Vector2f(scale, scale)); // ? Scale configurable
                Texture* tex = assets->GetAsset<Texture>(texPath);
                if (!tex) tex = assets->LoadAsset<Texture>(texPath);
                if (tex) icon->CreateComponent<SpriteRenderer>(tex);
                };

            createIcon("IconBasic", 100.f, "towerDefense_tile250.png", 0.5f); // ? Ajuste ce float
            createIcon("IconAA", 200.f, "towerDefense_tile205.png", 1.f); // ? Et celui-ci

            std::cout << "[TD2] Scene initialisee." << std::endl;
        }
    }
}