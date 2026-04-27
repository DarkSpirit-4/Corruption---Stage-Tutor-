#pragma once
#include "Core/Component.h"
#include "Maths/Vector2.h"

namespace Match3
{
    class GemComponent : public Component
    {
    public:
        int gridX = 0;
        int gridY = 0;
        int type = 0;

        // --- NOUVEAU : Pour l'animation ---
        Maths::Vector2f targetPos;
        bool isMoving = false;
        float speed = 5.0f; // Vitesse de l'animation
    };
}