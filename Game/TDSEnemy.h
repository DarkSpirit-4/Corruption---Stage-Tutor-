#pragma once
#include "Core/Component.h"
#include "Maths/Vector2.h"
#include "Assets/Texture.h"
#include <SFML/Graphics.hpp>
#include <vector>

namespace TopDown {

    class TDSMap;

    enum class TDSEnemyType { Chaser, Shooter, Tank, Patrol };
    enum class EnemyState { Idle, Patrol, Chase, Attack, LostPlayer };

    class TDSEnemy : public Component
    {
    public:
        Texture* texture = nullptr; 
        Texture* textureHold = nullptr;  

        float         hp = 8.f;
        float         maxHp = 8.f;
        float         speed = 80.f;
        float         radius = 20.f;
        int           score = 100;
        float detectionRange = 300.f;
        float attackRange = 200.f;

        TDSEnemyType  type = TDSEnemyType::Chaser;
        TDSMap* mapRef = nullptr;
        Texture* bulletTex = nullptr;

        // Spawn context
        bool spawnedInHouse = false;  // true = idle au spawn, false = patrouille

        bool IsDead()    const { return dead; }
        EnemyState GetState() const { return state; }
        void TakeDamage(float dmg);

        void Start()  override;
        void Update(float dt) override;
        void Render(sf::RenderWindow* window) override;
        void Present() override;

    private:
        // --- State Machine ---
        EnemyState state = EnemyState::Idle;
        float      stateTimer = 0.f;

        // Transitions
        void UpdateIdle(float dt);
        void UpdatePatrol(float dt);
        void UpdateChase(float dt);
        void UpdateAttack(float dt);
        void UpdateLostPlayer(float dt);

        void SetState(EnemyState newState);
        bool CanSeePlayer(Maths::Vector2f playerPos) const;

        // --- Patrol ---
        std::vector<Maths::Vector2f> patrolPoints;
        int   patrolIdx = 0;
        bool  patrolForward = true;
        void  BuildPatrolPoints();
        void  MoveToward(Maths::Vector2f target, float dt);

        // --- LostPlayer ---
        Maths::Vector2f lastKnownPlayerPos = Maths::Vector2f(0.f, 0.f);
        float           lostTimer = 0.f;

        // --- Tir ---
        float shootTimer = 0.f;
        float shootRate = 0.8f;

        void  ShootAtPlayer(Maths::Vector2f playerPos);
        void  ShootInDirection(Maths::Vector2f dir);  // pour le Patrol shooter

        // --- Mouvement avec collision ---
        void MoveWithCollision(Maths::Vector2f delta, float dt);

        // --- Rendu ---
        float angle = 0.f;
        bool  dead = false;
        bool  done = false;

        // Flash rouge quand touché
        float hitFlash = 0.f;
    };
}