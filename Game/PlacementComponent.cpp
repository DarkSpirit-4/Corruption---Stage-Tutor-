#include "PlacementComponent.h"
#include "Engine.h"
#include "Modules/WindowModule.h"
#include "Modules/InputModule.h"
#include "Modules/AssetsModule.h"
#include "Components/SpriteRenderer.h"
#include "MapData.h"
#include "Core/GameObject.h"
#include "Core/Scene.h"
#include <iostream>
#include <cmath>

namespace TowerDefense2 {

    void PlacementComponent::Update(float _dt) {
        auto* mm = Engine::GetInstance()->GetModuleManager();
        auto* input = mm->GetModule<InputModule>();
        auto* windowMod = mm->GetModule<WindowModule>();
        auto* assets = mm->GetModule<AssetsModule>();

        if (!input || !windowMod || !assets) return;

        sf::RenderWindow* window = windowMod->GetWindow();
        if (!window) return;

        sf::Vector2i pixelPos = sf::Mouse::getPosition(*window);
        sf::Vector2f worldPos = window->mapPixelToCoords(pixelPos);

        if (input->GetMouseButtonDown(sf::Mouse::Button::Left)) {
            std::cout << "[DEBUG] Clic | world=("
                << worldPos.x << "," << worldPos.y
                << ") holding=" << m_isHoldingTurret << std::endl;
        }

        // ANNULATION
        if (m_isHoldingTurret && input->GetMouseButtonDown(sf::Mouse::Button::Right)) {
            m_isHoldingTurret = false;
            std::cout << "[UI] Selection annulee." << std::endl;
            return;
        }

        if (!input->GetMouseButtonDown(sf::Mouse::Button::Left)) return;

        // --- ÉTAPE A : SÉLECTION ---
        if (!m_isHoldingTurret) {
            if (worldPos.y >= 660.0f && worldPos.y <= 740.0f) {
                if (worldPos.x >= 60.0f && worldPos.x <= 140.0f) {
                    m_selectedType = TurretType::BASIC;
                    m_isHoldingTurret = true;
                    std::cout << ">>> Tourelle BASIQUE selectionnee" << std::endl;
                }
                else if (worldPos.x >= 160.0f && worldPos.x <= 240.0f) {
                    m_selectedType = TurretType::ANTI_TANK;
                    m_isHoldingTurret = true;
                    std::cout << ">>> Tourelle ANTI-AIR selectionnee" << std::endl;
                }
            }
            return;
        }

        // --- ÉTAPE B : PLACEMENT ---
        if (worldPos.y >= 650.0f) return;

        int gx = static_cast<int>(std::floor(worldPos.x / 64.0f));
        int gy = static_cast<int>(std::floor(worldPos.y / 64.0f));

        if (gx < 0 || gx >= MapData::WIDTH || gy < 0 || gy >= MapData::HEIGHT) return;

        if (MapData::level1[gy][gx] != 0) {
            std::cout << "[GAME] Case occupee." << std::endl;
            return;
        }

        Scene* scene = GetOwner()->GetScene();
        if (!scene) return;

        GameObject* turret = scene->CreateGameObject(
            "Turret_" + std::to_string(gx) + "_" + std::to_string(gy)
        );
        turret->SetPosition(Maths::Vector2f(gx * 64.0f + 32.0f, gy * 64.0f + 32.0f));

        // ? Taille différente selon le type
        if (m_selectedType == TurretType::BASIC)
            turret->SetScale(Maths::Vector2f(0.5f, 0.5f)); // ? Ajuste pour BASIC
        else
            turret->SetScale(Maths::Vector2f(1.f, 1.f)); // ? Ajuste pour ANTI_TANK

        TurretT* tComp = turret->CreateComponent<TurretT>();
        tComp->SetType(m_selectedType);

        const std::string texName = (m_selectedType == TurretType::BASIC)
            ? "towerDefense_tile250.png"
            : "towerDefense_tile205.png";

        Texture* tex = assets->GetAsset<Texture>(texName);
        if (!tex) tex = assets->LoadAsset<Texture>(texName);
        if (tex) turret->CreateComponent<SpriteRenderer>(tex);

        MapData::level1[gy][gx] = 9;
        m_isHoldingTurret = false;
        std::cout << "[GAME] Tourelle posee en " << gx << ":" << gy << std::endl;
    }

} // namespace TowerDefense2