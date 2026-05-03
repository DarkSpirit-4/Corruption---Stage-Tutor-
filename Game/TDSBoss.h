#pragma once
#include "Core/Component.h"
#include "Maths/Vector2.h"
#include "Assets/Texture.h"
#include <SFML/Graphics.hpp>

namespace TopDown {

    class TDSMap;

    enum class BossPhase { Phase1, Phase2, Dead };

    class TDSBoss : public Component
    {
    public:
        float    hp = 60.f;
        float    maxHp = 60.f;
        float    radius = 45.f;
        float    speed = 55.f;
        int      score = 2000;

        Texture* texture = nullptr;
        Texture* textureMachine = nullptr;
        Texture* bulletTex = nullptr;

        TDSMap* mapRef = nullptr;

        bool IsDead() const { return phase == BossPhase::Dead; }
        void TakeDamage(float dmg);

        void Start()   override;
        void Update(float dt) override;
        void Render(sf::RenderWindow* window) override;
        void Present() override;

    private:
        BossPhase phase = BossPhase::Phase1;
        float     shootTimer = 0.f;
        float     moveTimer = 0.f;
        float     angle = 0.f;
        float     orbitAngle = 0.f;  
        bool      done = false;

        Maths::Vector2f targetPos;

        void Phase1Update(float dt);
        void Phase2Update(float dt);
        void ShootSpiral();
        void ShootBurst(int count);
        void MoveToward(Maths::Vector2f target, float dt);
        void ChooseNewTarget();
    };

}