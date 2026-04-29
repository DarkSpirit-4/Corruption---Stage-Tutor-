#pragma once
#include "Core/Component.h"
#include <SFML/System/Vector2.hpp>

class SpriteRenderer;
class GameObject;

namespace Clicker2 {

    class Clicker2Logic final : public Component
    {
    public:
        void Update(float _dt) override;
        void OnGUI() override;

    private:
        int m_money = 0;
        int m_gems = 0;
        bool m_canClick = true;

        int m_autoCoinCount = 0;
        float m_autoCoinTimer = 0.0f;
        float m_autoCoinDelay = 5.0f;
        float m_autoCoinPrice = 50.0f;

        GameObject* m_feedbackIcon = nullptr;
        float m_iconDisplayTimer = 0.0f;
    };
}