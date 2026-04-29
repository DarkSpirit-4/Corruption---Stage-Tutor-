#pragma once
#include "Core/Component.h"
#include "Maths/Vector2.h"
#include <SFML/Graphics.hpp>
#include "Assets/Texture.h"

namespace Match3 {

    class GemComponent : public Component
    {
    public:
        int   gridX = 0;
        int   gridY = 0;
        int   type = 0;

        Maths::Vector2f targetPos;
        bool  isMoving = false;
        float speed = 5.0f;
        bool  isSelected = false;
        Texture* texture = nullptr;


        float spawnTimer = 0.f;
        float spawnDuration = 0.35f;
        bool  isSpawning = true;


        float destroyTimer = 0.f;
        float destroyDuration = 0.18f;
        bool  isDestroying = false;

        void StartSpawnAnimation();
        void StartDestroyAnimation();

        void Update(float dt) override;
        void Render(sf::RenderWindow* window) override;
    };

}