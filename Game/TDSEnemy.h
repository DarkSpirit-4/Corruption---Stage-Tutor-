#pragma once
#include "Core/Component.h"
#include "Maths/Vector2.h"
#include "Assets/Texture.h"
#include <SFML/Graphics.hpp>
#include <vector>

namespace TopDown {

    // -----------------------------------------------------------------------
    //  Types d'ennemis
    // -----------------------------------------------------------------------
    enum class TDSEnemyType
    {
        Melee,      // Corps-a-corps : fonce sur le joueur et frappe au contact
        Ranged      // Distance      : s'arrete a portee et tire des rafales
    };

    // -----------------------------------------------------------------------
    //  Etats de la StateMachine
    // -----------------------------------------------------------------------
    enum class EnemyState
    {
        Idle,       // Immobile (spawn dans une maison)
        Patrol,     // Patrouille sur un chemin (spawn dans un couloir)
        Chase,      // Poursuit le joueur (detecte dans le rayon de detection)
        Attack      // Attaque le joueur (a portee d'attaque)
    };

    // -----------------------------------------------------------------------
    //  Composant ennemi
    // -----------------------------------------------------------------------
    class TDSEnemy : public Component
    {
    public:
        // --- Stats publiques (configurables par le WaveManager) ---
        float        hp = 3.f;
        float        maxHp = 3.f;
        float        speed = 80.f;
        float        radius = 20.f;
        int          score = 100;
        TDSEnemyType type = TDSEnemyType::Melee;
        Texture* texture = nullptr;

        // --- Rayons de perception ---
        float detectionRange = 200.f;   // Distance a laquelle l'ennemi "voit" le joueur
        float attackRange = 35.f;    // Distance a laquelle l'ennemi attaque (Melee)
        float shootRange = 250.f;   // Distance a laquelle le Ranged tire

        // --- Waypoints de patrouille (remplis par le WaveManager) ---
        std::vector<Maths::Vector2f> patrolPoints;

        // --- Interface ---
        bool       IsDead()     const { return m_dead; }
        EnemyState GetState()   const { return m_state; }
        void       TakeDamage(float dmg);

        // Initialise l'etat de depart (appele par le WaveManager apres spawn)
        void SetInitialState(EnemyState state);

        void Update(float dt)               override;
        void Render(sf::RenderWindow* win)  override;
        void Present()                      override;

    private:
        // --- StateMachine ---
        EnemyState m_state = EnemyState::Idle;
        EnemyState m_prevState = EnemyState::Idle;

        void EnterState(EnemyState next);
        void UpdateIdle(float dt);
        void UpdatePatrol(float dt);
        void UpdateChase(float dt);
        void UpdateAttack(float dt);

        // --- Logique interne ---
        bool  FindPlayer(Maths::Vector2f& outPos) const;
        float DistToPlayer()                      const;
        void  MoveToward(Maths::Vector2f target, float dt);
        void  ShootAt(Maths::Vector2f target);
        void  MeleeHit();

        // --- Patrol ---
        int   m_patrolIdx = 0;
        float m_patrolWaitTime = 0.f;   // temps d'attente au waypoint

        // --- Combat ---
        float m_shootTimer = 0.f;
        float m_shootRate = 1.8f;    // secondes entre deux tirs (Ranged)
        float m_attackTimer = 0.f;
        float m_attackRate = 0.8f;    // secondes entre deux frappes (Melee)

        // --- Perte de vue (Chase -> Patrol apres X secondes sans voir le joueur) ---
        float           m_lostSightTimer = 0.f;
        Maths::Vector2f m_lastKnownPlayerPos = {};  // derniere position connue du joueur
        static constexpr float LOST_SIGHT_DELAY = 3.f;

        // --- Rendu ---
        float m_angle = 0.f;   // rotation du sprite en degres

        // --- Etat de vie ---
        bool m_dead = false;
        bool m_done = false;    // sorti de la map
    };

}