#include "TDSEnemy.h"
#include "TDSBullet.h"
#include "TDSGameState.h"
#include "TDSPlayer.h"
#include "SpawnQueue.h"
#include "Core/GameObject.h"
#include "Core/Scene.h"
#include <cmath>
#include <algorithm>

static constexpr float PI = 3.14159265f;

namespace TopDown {


    bool TDSEnemy::FindPlayer(Maths::Vector2f& outPos) const
    {
        Scene* scene = GetOwner()->GetScene();
        for (const auto& go : scene->GetGameObjects())
        {
            if (go->IsMarkedForDeletion()) continue;
            auto* p = go->GetComponent<TDSPlayer>();
            if (p && !p->IsDead()) { outPos = go->GetPosition(); return true; }
        }
        return false;
    }

    float TDSEnemy::DistToPlayer() const
    {
        Maths::Vector2f pPos;
        if (!FindPlayer(pPos)) return 1e9f;
        Maths::Vector2f pos = GetOwner()->GetPosition();
        float dx = pPos.x - pos.x, dy = pPos.y - pos.y;
        return std::sqrt(dx * dx + dy * dy);
    }

    void TDSEnemy::MoveToward(Maths::Vector2f target, float dt)
    {
        Maths::Vector2f pos = GetOwner()->GetPosition();
        float dx = target.x - pos.x;
        float dy = target.y - pos.y;
        float dist = std::sqrt(dx * dx + dy * dy);
        if (dist < 1.f) return;

        m_angle = std::atan2(dy, dx) * 180.f / PI;
        pos.x += (dx / dist) * speed * dt;
        pos.y += (dy / dist) * speed * dt;
        GetOwner()->SetPosition(pos);
    }

    void TDSEnemy::ShootAt(Maths::Vector2f target)
    {
        Scene* scene = GetOwner()->GetScene();
        Maths::Vector2f pos = GetOwner()->GetPosition();
        float dx = target.x - pos.x;
        float dy = target.y - pos.y;
        float dist = std::sqrt(dx * dx + dy * dy);
        if (dist < 1.f) return;

        m_angle = std::atan2(dy, dx) * 180.f / PI;

        // Le Ranged tire 1 balle precise, avec un leger spread de 3 balles
        static constexpr int   BULLET_COUNT = 3;
        static constexpr float SPREAD_DEG = 10.f;

        static int eid = 0;
        for (int i = 0; i < BULLET_COUNT; i++)
        {
            float baseAngle = std::atan2(dy, dx);
            float offset = (i - BULLET_COUNT / 2) * SPREAD_DEG * PI / 180.f;
            float a = baseAngle + offset;
            Maths::Vector2f dir = { std::cos(a), std::sin(a) };

            TowerDefence::SpawnQueue::Get().Push([scene, pos, dir, eid_val = eid++]()
                {
                    GameObject* obj = scene->CreateGameObject("EBullet_" + std::to_string(eid_val));
                    obj->SetPosition(pos);
                    auto* b = obj->CreateComponent<TDSBullet>();
                    b->direction = dir;
                    b->speed = 220.f;
                    b->isEnemy = true;
                    b->radius = 6.f;
                    b->damage = 1.f;
                });
        }
    }

    void TDSEnemy::MeleeHit()
    {
        // La collision corps-a-corps est geree par TDSCollision.
        // Cette methode existe pour un eventuel effet visuel / son futur.
    }

    // =======================================================================
    //  StateMachine - transitions
    // =======================================================================

    void TDSEnemy::SetInitialState(EnemyState state)
    {
        m_state = state;
        m_prevState = state;
        // Initialise la derniere position connue du joueur a sa propre position
        // (sera ecrasee des le premier contact visuel)
        m_lastKnownPlayerPos = GetOwner()->GetPosition();
    }

    void TDSEnemy::EnterState(EnemyState next)
    {
        m_prevState = m_state;
        m_state = next;

        // Reinitialisation des timers a l'entree d'un etat
        switch (next)
        {
        case EnemyState::Patrol:
            m_patrolWaitTime = 0.f;
            // Si on revient en patrouille apres avoir perdu le joueur,
            // on cherche le waypoint le plus proche
            if (m_prevState == EnemyState::Chase && !patrolPoints.empty())
            {
                Maths::Vector2f pos = GetOwner()->GetPosition();
                float bestDist = 1e9f;
                for (int i = 0; i < (int)patrolPoints.size(); i++)
                {
                    float dx = patrolPoints[i].x - pos.x;
                    float dy = patrolPoints[i].y - pos.y;
                    float d = std::sqrt(dx * dx + dy * dy);
                    if (d < bestDist) { bestDist = d; m_patrolIdx = i; }
                }
            }
            break;

        case EnemyState::Chase:
            m_lostSightTimer = 0.f;
            break;

        case EnemyState::Attack:
            m_shootTimer = 0.f;
            m_attackTimer = 0.f;
            break;

        default:
            break;
        }
    }

    // =======================================================================
    //  StateMachine - etats
    // =======================================================================

    void TDSEnemy::UpdateIdle(float /*dt*/)
    {
        // En Idle : rien, on attend juste de detecter le joueur
        if (DistToPlayer() <= detectionRange)
            EnterState(EnemyState::Chase);
    }

    void TDSEnemy::UpdatePatrol(float dt)
    {
        // Transition : joueur detecte -> Chase
        if (DistToPlayer() <= detectionRange)
        {
            EnterState(EnemyState::Chase);
            return;
        }

        if (patrolPoints.empty()) return;

        Maths::Vector2f target = patrolPoints[m_patrolIdx];
        Maths::Vector2f pos = GetOwner()->GetPosition();

        float dx = target.x - pos.x;
        float dy = target.y - pos.y;
        float dist = std::sqrt(dx * dx + dy * dy);

        if (dist < 12.f)
        {
            // Attente au waypoint (petite pause naturelle)
            m_patrolWaitTime += dt;
            if (m_patrolWaitTime >= 1.2f)
            {
                m_patrolWaitTime = 0.f;
                m_patrolIdx = (m_patrolIdx + 1) % (int)patrolPoints.size();
            }
        }
        else
        {
            MoveToward(target, dt);
        }
    }

    void TDSEnemy::UpdateChase(float dt)
    {
        Maths::Vector2f playerPos;
        bool playerExists = FindPlayer(playerPos);

        // Joueur mort -> on arrete tout
        if (!playerExists) return;

        float dist = DistToPlayer();

        // Perte de vue = joueur hors du rayon de detection
        bool canSee = (dist <= detectionRange);

        if (!canSee)
        {
            m_lostSightTimer += dt;
            if (m_lostSightTimer >= LOST_SIGHT_DELAY)
            {
                // On retourne patrouiller si on a des waypoints, sinon Idle
                if (!patrolPoints.empty())
                    EnterState(EnemyState::Patrol);
                else
                    EnterState(EnemyState::Idle);
            }
            else
            {
                // On continue dans la derniere direction connue pendant le delai
                MoveToward(m_lastKnownPlayerPos, dt);
            }
            return;
        }

        // Joueur visible : on remet le timer a zero et on met a jour la position connue
        m_lostSightTimer = 0.f;
        m_lastKnownPlayerPos = playerPos;

        // Transition vers Attack
        float range = (type == TDSEnemyType::Melee) ? attackRange : shootRange;
        if (dist <= range)
        {
            EnterState(EnemyState::Attack);
            return;
        }

        MoveToward(playerPos, dt);
    }

    void TDSEnemy::UpdateAttack(float dt)
    {
        Maths::Vector2f playerPos;
        bool playerExists = FindPlayer(playerPos);

        // Joueur mort -> retour Idle/Patrol
        if (!playerExists)
        {
            if (!patrolPoints.empty()) EnterState(EnemyState::Patrol);
            else                       EnterState(EnemyState::Idle);
            return;
        }

        float dist = DistToPlayer();
        float range = (type == TDSEnemyType::Melee) ? attackRange : shootRange;

        // Joueur hors portee -> on rechasse
        if (dist > range * 1.4f)
        {
            m_lastKnownPlayerPos = playerPos;
            EnterState(EnemyState::Chase);
            return;
        }

        // Orientation vers le joueur
        Maths::Vector2f pos = GetOwner()->GetPosition();
        float dx = playerPos.x - pos.x;
        float dy = playerPos.y - pos.y;
        m_angle = std::atan2(dy, dx) * 180.f / PI;

        if (type == TDSEnemyType::Melee)
        {
            // Le Melee fonce et frappe au contact (TDSCollision gere les degats)
            MoveToward(playerPos, dt);
        }
        else
        {
            // Le Ranged se repositionne legerement pour garder la distance ideale
            // puis tire des rafales
            constexpr float IDEAL_DIST_FACTOR = 0.75f;
            float idealDist = shootRange * IDEAL_DIST_FACTOR;
            if (dist < idealDist * 0.6f)
            {
                // Trop pres : on recule
                Maths::Vector2f away;
                away.x = pos.x - (dx / (dist + 0.001f)) * speed * 0.5f * dt;
                away.y = pos.y - (dy / (dist + 0.001f)) * speed * 0.5f * dt;
                GetOwner()->SetPosition(away);
            }

            m_shootTimer += dt;
            if (m_shootTimer >= m_shootRate)
            {
                m_shootTimer = 0.f;
                ShootAt(playerPos);
            }
        }
    }

    // =======================================================================
    //  Interface Component
    // =======================================================================

    void TDSEnemy::TakeDamage(float dmg)
    {
        if (m_dead) return;
        hp -= dmg;
        if (hp <= 0.f)
        {
            m_dead = true;
            TDSGameState::Get().score += score;
        }
        else
        {
            // Si on nous attaque et qu'on est Idle/Patrol -> on reagit
            if (m_state == EnemyState::Idle || m_state == EnemyState::Patrol)
                EnterState(EnemyState::Chase);
        }
    }

    void TDSEnemy::Update(float dt)
    {
        if (m_dead || m_done || TDSGameState::Get().gameOver) return;

        switch (m_state)
        {
        case EnemyState::Idle:    UpdateIdle(dt);    break;
        case EnemyState::Patrol:  UpdatePatrol(dt);  break;
        case EnemyState::Chase:   UpdateChase(dt);   break;
        case EnemyState::Attack:  UpdateAttack(dt);  break;
        }
    }

    void TDSEnemy::Render(sf::RenderWindow* window)
    {
        if (m_dead || m_done) return;
        Maths::Vector2f pos = GetOwner()->GetPosition();

        if (texture)
        {
            const sf::Texture& tex = texture->GetTexture();
            sf::Vector2u        texSz = tex.getSize();
            sf::Sprite          sprite(tex);
            sprite.setOrigin({ texSz.x / 2.f, texSz.y / 2.f });
            sprite.setPosition({ pos.x, pos.y });
            float s = (radius * 2.f) / static_cast<float>(texSz.x);
            sprite.setScale({ s, s });
            sprite.setRotation(sf::degrees(m_angle + 90.f));

            // Teinte selon l'etat (debug visuel, a retirer quand les assets arrivent)
            switch (m_state)
            {
            case EnemyState::Idle:   sprite.setColor(sf::Color(180, 180, 255)); break;
            case EnemyState::Patrol: sprite.setColor(sf::Color(180, 255, 180)); break;
            case EnemyState::Chase:  sprite.setColor(sf::Color(255, 220, 100)); break;
            case EnemyState::Attack: sprite.setColor(sf::Color(255, 100, 100)); break;
            }
            window->draw(sprite);
        }
        else
        {
            if (type == TDSEnemyType::Melee)
            {
                // MELEE : carre rouge agressif avec bordure epaisse
                sf::RectangleShape body({ radius * 2.f, radius * 2.f });
                body.setOrigin({ radius, radius });
                body.setPosition({ pos.x, pos.y });
                body.setRotation(sf::degrees(m_angle + 45.f));
                body.setFillColor(sf::Color(210, 40, 40));
                body.setOutlineColor(sf::Color(255, 120, 120));
                body.setOutlineThickness(3.f);
                window->draw(body);

                // Triangle 'dent' pour montrer la direction d'attaque
                sf::ConvexShape tooth;
                tooth.setPointCount(3);
                float r = m_angle * PI / 180.f;
                tooth.setPoint(0, { std::cos(r) * radius * 1.4f,          std::sin(r) * radius * 1.4f });
                tooth.setPoint(1, { std::cos(r + 0.4f) * radius * 0.7f,   std::sin(r + 0.4f) * radius * 0.7f });
                tooth.setPoint(2, { std::cos(r - 0.4f) * radius * 0.7f,   std::sin(r - 0.4f) * radius * 0.7f });
                tooth.setPosition({ pos.x, pos.y });
                tooth.setFillColor(sf::Color(255, 80, 80));
                window->draw(tooth);
            }
            else
            {
                // RANGED : cercle bleu avec anneau externe (evoque une portee)
                sf::CircleShape outer(radius * 1.35f);
                outer.setOrigin({ radius * 1.35f, radius * 1.35f });
                outer.setPosition({ pos.x, pos.y });
                outer.setFillColor(sf::Color::Transparent);
                outer.setOutlineColor(sf::Color(60, 160, 255, 140));
                outer.setOutlineThickness(2.f);
                window->draw(outer);

                sf::CircleShape body(radius);
                body.setOrigin({ radius, radius });
                body.setPosition({ pos.x, pos.y });
                body.setFillColor(sf::Color(40, 100, 210));
                body.setOutlineColor(sf::Color(100, 180, 255));
                body.setOutlineThickness(2.5f);
                window->draw(body);

                // Canon : ligne pointant vers le joueur
                sf::RectangleShape gun({ radius * 1.3f, 4.f });
                gun.setOrigin({ 0.f, 2.f });
                gun.setPosition({ pos.x, pos.y });
                gun.setRotation(sf::degrees(m_angle));
                gun.setFillColor(sf::Color(160, 210, 255));
                window->draw(gun);
            }
        }

        // Barre de vie
        float barW = radius * 2.f;
        float barX = pos.x - radius;
        float barY = pos.y - radius - 10.f;

        sf::RectangleShape bgBar({ barW, 5.f });
        bgBar.setPosition({ barX, barY });
        bgBar.setFillColor(sf::Color(60, 20, 20));
        window->draw(bgBar);

        float ratio = std::max(0.f, hp / maxHp);
        sf::RectangleShape hpBar({ barW * ratio, 5.f });
        hpBar.setPosition({ barX, barY });
        hpBar.setFillColor(sf::Color(80, 220, 80));
        window->draw(hpBar);

        // Indicateur d'etat (debug, a retirer en prod)
        // (un cercle de couleur en miniature en haut a gauche de l'ennemi)
        static const sf::Color STATE_COLORS[] = {
            sf::Color(100, 100, 255),  // Idle   = bleu
            sf::Color(100, 255, 100),  // Patrol = vert
            sf::Color(255, 200, 0),    // Chase  = jaune
            sf::Color(255, 60,  60),   // Attack = rouge
        };
        sf::CircleShape dot(4.f);
        dot.setOrigin({ 4.f, 4.f });
        dot.setPosition({ barX + barW - 4.f, barY - 6.f });
        dot.setFillColor(STATE_COLORS[static_cast<int>(m_state)]);
        window->draw(dot);
    }

    void TDSEnemy::Present()
    {
        if (m_dead || m_done) GetOwner()->MarkForDeletion();
    }

}