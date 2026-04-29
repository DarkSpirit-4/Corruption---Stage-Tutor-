#include "Clicker2Logic.h"
#include "Core/GameObject.h"
#include "Core/Scene.h"
#include "Engine.h"
#include "Modules/InputModule.h"
#include "Modules/WindowModule.h"
#include "Modules/AssetsModule.h"
#include "Components/SpriteRenderer.h"
#include <imgui.h>
#include <iostream>
#include <cmath>
#include <algorithm>

namespace Clicker2 {

    void Clicker2Logic::Update(float _dt) {
        auto* mm = Engine::GetInstance()->GetModuleManager();
        auto* input = mm->GetModule<InputModule>();
        auto* windowMod = mm->GetModule<WindowModule>();

        if (!input || !windowMod) return;

        // CLIC MANUEL
        if (input->GetMouseButtonDown(sf::Mouse::Button::Left)) {
            if (m_canClick) {
                sf::RenderWindow* win = windowMod->GetWindow();
                sf::Vector2f worldPos = win->mapPixelToCoords(sf::Mouse::getPosition(*win));
                Maths::Vector2f pos = GetOwner()->GetPosition();

                if (std::abs(worldPos.x - pos.x) < 32.0f && std::abs(worldPos.y - pos.y) < 32.0f) {
                    m_money++;
                    if (std::rand() % 75 == 0) m_gems++;
                    GetOwner()->SetScale(Maths::Vector2f(1.10f, 1.10f));
                }
                m_canClick = false;
            }
        }
        else {
            m_canClick = true;
            Maths::Vector2f currentScale = GetOwner()->GetScale();
            if (currentScale.x > 1.0f) {
                float s = std::max(1.0f, currentScale.x - (2.0f * _dt));
                GetOwner()->SetScale(Maths::Vector2f(s, s));
            }
        }

        // AUTO-COIN
        if (m_autoCoinCount > 0) {
            m_autoCoinTimer += _dt;
            if (m_autoCoinTimer >= m_autoCoinDelay) {
                m_money += m_autoCoinCount;
                m_autoCoinTimer = 0.0f;

                m_iconDisplayTimer = 0.6f;

                if (!m_feedbackIcon) {
                    Scene* s = GetOwner()->GetScene();
                    m_feedbackIcon = s->CreateGameObject("FeedbackCoin");
                    auto* assets = mm->GetModule<AssetsModule>();
                    Texture* tex = assets->LoadAsset<Texture>("coin_06.png");
                    if (tex) m_feedbackIcon->CreateComponent<SpriteRenderer>(tex);
                }

                if (m_feedbackIcon) {
                    m_feedbackIcon->SetPosition(GetOwner()->GetPosition());
                    m_feedbackIcon->SetScale(Maths::Vector2f(0.5f, 0.5f));
                }
            }
        }

        // --- 3. ANIMATION FEEDBACK ---
        if (m_iconDisplayTimer > 0.0f && m_feedbackIcon) {
            m_iconDisplayTimer -= _dt;
            Maths::Vector2f p = m_feedbackIcon->GetPosition();

            m_feedbackIcon->SetPosition(Maths::Vector2f(p.x, p.y - (100.0f * _dt)));

            float s = std::max(0.0f, m_iconDisplayTimer / 0.6f) * 0.4;
            m_feedbackIcon->SetScale(Maths::Vector2f(s, s));

        }
        else if (m_feedbackIcon) {
            m_feedbackIcon->SetScale(Maths::Vector2f(0.f, 0.f));
        }
    }

    void Clicker2Logic::OnGUI() {
        ImGui::SetNextWindowPos(ImVec2(450, 20), ImGuiCond_Always);
        ImGui::Begin("Stats", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoBackground);
        ImGui::SetWindowFontScale(2.0f);
        ImGui::TextColored(ImVec4(1, 0.8f, 0, 1), "$ %d", m_money);
        ImGui::TextColored(ImVec4(0, 0.8f, 1, 1), "Gems: %d", m_gems);
        ImGui::End();

        ImGui::SetNextWindowPos(ImVec2(20, 20), ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(250, 200));
        ImGui::Begin("Shop", nullptr, ImGuiWindowFlags_NoTitleBar);
        ImGui::Text("UPGRADES");
        ImGui::Separator();

        bool canBuy = (m_money >= (int)m_autoCoinPrice);
        std::string label = "Auto-Coin ($" + std::to_string((int)m_autoCoinPrice) + ")";

        if (!canBuy) ImGui::BeginDisabled();

        if (ImGui::Button(label.c_str(), ImVec2(230, 40))) {
            m_money -= (int)m_autoCoinPrice;
            m_autoCoinCount++;
            m_autoCoinPrice *= 1.10f;
            m_autoCoinDelay = std::max(0.2f, m_autoCoinDelay - 0.2f);
        }

        if (!canBuy) ImGui::EndDisabled();

        ImGui::Text("Niveau: %d", m_autoCoinCount);
        ImGui::Text("Vitesse: %.1fs", m_autoCoinDelay);
        ImGui::End();
    }
}