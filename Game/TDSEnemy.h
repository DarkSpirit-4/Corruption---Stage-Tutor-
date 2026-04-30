#pragma once
#include "Core/Component.h"
#include "Maths/Vector2.h"
#include "Assets/Texture.h"
#include <SFML/Graphics.hpp>

namespace TopDown {

    enum class TDSEnemyType { Chaser, Shooter, Tank };

    class TDSEnemy : public Component
    {
    public:
        float          hp = 3.f;
        float          maxHp = 3.f;
        float          speed = 80.f;
        float          radius = 20.f;
        int            score = 100;
        TDSEnemyType   type = TDSEnemyType::Chaser;
        Texture* texture = nullptr;

        bool IsDead() const { return dead; }
        void TakeDamage(float dmg);

        void Update(float dt) override;
        void Render(sf::RenderWindow* window) override;
        void Present() override;

    private:
        float shootTimer = 0.f;
        float shootRate = 2.f;
        float angle = 0.f;
        bool  dead = false;
        bool  done = false;

        void ShootAtPlayer(float dt);
        void ChasePlayer(float dt);
    };

}