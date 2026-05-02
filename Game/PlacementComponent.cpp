#include "PlacementComponent.h"
#include "TD2GameState.h"
#include "TD2HUD.h"
#include "Engine.h"
#include "Modules/WindowModule.h"
#include "Modules/InputModule.h"
#include "Modules/AssetsModule.h"
#include "Components/SpriteRenderer.h"
#include "MapData.h"
#include "Core/GameObject.h"
#include "Core/Scene.h"
#include "TurretT.h"
#include <iostream>
#include <cmath>

namespace TowerDefense2 {

    static int GetCurrentCost(TurretType type) {
        auto& gs = TD2GameState::Get();
        if (type == TurretType::ANTI_AIR) return 200;
        return gs.GetBasicTurretCost();
    }

    static TD2HUD* FindHUD(Scene* scene) {
        if (!scene) return nullptr;
        for (const auto& go : scene->GetGameObjects()) {
            if (TD2HUD* h = go->GetComponent<TD2HUD>()) return h;
        }
        return nullptr;
    }

    void PlacementComponent::Update(float _dt) {
        auto* mm = Engine::GetInstance()->GetModuleManager();
        auto* input = mm->GetModule<InputModule>();
        auto* windowMod = mm->GetModule<WindowModule>();
        auto* assets = mm->GetModule<AssetsModule>();

        if (!input || !windowMod || !assets) return;

        sf::RenderWindow* window = windowMod->GetWindow();
        if (!window) return;

        sf::Vector2f worldPos = window->mapPixelToCoords(sf::Mouse::getPosition(*window));
        auto& gs = TD2GameState::Get();

        if (m_isHoldingTurret && input->GetMouseButtonDown(sf::Mouse::Button::Right)) {
            m_isHoldingTurret = false;
            if (TD2HUD* hud = FindHUD(GetOwner()->GetScene()))
                hud->SetSelectedType(m_selectedType, false);
            return;
        }

        if (!input->GetMouseButtonDown(sf::Mouse::Button::Left)) return;

        if (!m_isHoldingTurret) {
            if (worldPos.y >= 650.f && worldPos.y <= 740.f) {
                if (worldPos.x >= 60.f && worldPos.x <= 140.f) {
                    if (gs.money >= gs.GetBasicTurretCost()) {
                        m_selectedType = TurretType::BASIC;
                        m_isHoldingTurret = true;
                    }
                }
                else if (worldPos.x >= 160.f && worldPos.x <= 240.f) {
                    if (gs.money >= 200) {
                        m_selectedType = TurretType::ANTI_AIR;
                        m_isHoldingTurret = true;
                    }
                }
                if (TD2HUD* hud = FindHUD(GetOwner()->GetScene()))
                    hud->SetSelectedType(m_selectedType, m_isHoldingTurret);
            }
            return;
        }

        if (worldPos.y >= 650.f) return;

        int gx = static_cast<int>(std::floor(worldPos.x / 64.f));
        int gy = static_cast<int>(std::floor(worldPos.y / 64.f));

        if (gx < 0 || gx >= MapData::WIDTH || gy < 0 || gy >= MapData::HEIGHT) return;
        if (MapData::level1[gy][gx] != 0) return;

        int cost = GetCurrentCost(m_selectedType);
        if (gs.money < cost) return;

        Scene* scene = GetOwner()->GetScene();
        GameObject* turret = scene->CreateGameObject("Turret_" + std::to_string(gx) + "_" + std::to_string(gy));
        turret->SetPosition(Maths::Vector2f(gx * 64.f + 32.f, gy * 64.f + 32.f));

        if (m_selectedType == TurretType::BASIC) {
            turret->SetScale(Maths::Vector2f(0.5f, 0.5f));
        } else {
            turret->SetScale(Maths::Vector2f(1.0f, 1.0f));
        }

        TurretT* tComp = turret->CreateComponent<TurretT>();
        tComp->SetType(m_selectedType);

        const std::string texName = (m_selectedType == TurretType::BASIC) ? "towerDefense_tile250.png" : "towerDefense_tile205.png";
        Texture* tex = assets->LoadAsset<Texture>(texName);
        if (tex) turret->CreateComponent<SpriteRenderer>(tex);

        gs.money -= cost;
        if (m_selectedType == TurretType::BASIC) gs.basicTurretCount++;

        MapData::level1[gy][gx] = 9;
        m_isHoldingTurret = false;

        if (TD2HUD* hud = FindHUD(scene))
            hud->SetSelectedType(m_selectedType, false);
    }
}