#pragma once
#include "Core/Component.h"
#include "Maths/Vector2.h"
#include <SFML/Graphics.hpp>
#include "Assets/Texture.h"

namespace TopDown {

    class TDSMap;

    class TDSPlayer : public Component
    {
    public:
        float    speed = 250.f;
        float    hp = 5.f;
        float    maxHp = 5.f;
        float    radius = 20.f;

        Texture* texture = nullptr;
        Texture* bulletTex = nullptr;   // ← cannonBall.png
        TDSMap* mapRef = nullptr;

        void TakeHit(float dmg);
        bool IsDead() const { return hp <= 0.f; }

        void Start()  override;
        void Update(float dt) override;
        void Render(sf::RenderWindow* window) override;

    private:
        float hitCooldown = 0.f;
        float angle = 0.f;
        float fireTimer = 0.f;

        void HandleMovement(float dt);
        void HandleAiming();
        void HandleShooting(float dt);
        void HandleReload(float dt);
        void HandlePickups();
        void Shoot();
    };

}