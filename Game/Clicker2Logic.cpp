#include "Clicker2Logic.h"
#include "Core/GameObject.h"
#include "Core/Scene.h"
#include "Engine.h"
#include "Modules/InputModule.h"
#include "Modules/WindowModule.h"
#include "Modules/AssetsModule.h"
#include "Components/SpriteRenderer.h"
#include <iostream>
#include <cmath>
#include <algorithm>

namespace Clicker2 {

    void Clicker2Logic::Update(float _dt) {

        if (m_isVictory) return;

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
                    int gain = static_cast<int>(m_clickMultiplierGain * m_clickMoneyMultiplier);
                    m_money += gain;
                    if (std::rand() % m_gemChance == 0) m_gems++;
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
                int gain = static_cast<int>(m_multiplierGain * m_autoGainMultiplier);
                m_money += gain;
                m_autoCoinTimer = 0.0f;

                m_iconDisplayTimer = 0.6f;
                if (!m_feedbackIcon) {
                    Scene* s = GetOwner()->GetScene();
                    m_feedbackIcon = s->CreateGameObject("FeedbackCoin");
                    auto* assets = mm->GetModule<AssetsModule>();
                    Texture* tex = assets->GetAsset<Texture>("coin_06.png");
                    if (!tex) tex = assets->LoadAsset<Texture>("coin_06.png");
                    if (tex) m_feedbackIcon->CreateComponent<SpriteRenderer>(tex);
                }
                if (m_feedbackIcon) {
                    m_feedbackIcon->SetPosition(GetOwner()->GetPosition());
                    m_feedbackIcon->SetScale(Maths::Vector2f(0.5f, 0.5f));
                }
            }
        }

        if (m_iconDisplayTimer > 0.0f && m_feedbackIcon) {
            m_iconDisplayTimer -= _dt;
            Maths::Vector2f p = m_feedbackIcon->GetPosition();
            m_feedbackIcon->SetPosition(Maths::Vector2f(p.x, p.y - (100.0f * _dt)));
            float s = std::max(0.0f, (m_iconDisplayTimer / 0.6f) * 0.4f);
            m_feedbackIcon->SetScale(Maths::Vector2f(s, s));
        }
        else if (m_feedbackIcon) {
            m_feedbackIcon->SetScale(Maths::Vector2f(0.f, 0.f));
        }

        if (m_money >= VICTORY_AMOUNT) {
            m_isVictory = true;
        }
    }

    void Clicker2Logic::OnGUI() {}
}