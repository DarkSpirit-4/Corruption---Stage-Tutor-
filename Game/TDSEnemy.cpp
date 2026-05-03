#include "TDSEnemy.h"
#include "TDSBullet.h"
#include "TDSGameState.h"
#include "TDSPlayer.h"
#include "TDSMap.h"
#include "SpawnQueue.h"
#include "Core/GameObject.h"
#include "Core/Scene.h"
#include <cmath>
#include <cstdlib>

static constexpr float PI = 3.14159265f;

namespace TopDown {

    // ─── Utilitaires ────────────────────────────────────────────────────────

    static float Dist(Maths::Vector2f a, Maths::Vector2f b)
    {
        float dx = a.x - b.x, dy = a.y - b.y;
        return std::sqrt(dx * dx + dy * dy);
    }

    static Maths::Vector2f Normalize(Maths::Vector2f v)
    {
        float len = std::sqrt(v.x * v.x + v.y * v.y);
        if (len < 0.001f) return { 0.f, 0.f };
        return { v.x / len, v.y / len };
    }

    static TDSPlayer* FindPlayer(Scene* scene, Maths::Vector2f& outPos)
    {
        for (const auto& go : scene->GetGameObjects())
        {
            if (go->IsMarkedForDeletion()) continue;
            auto* p = go->GetComponent<TDSPlayer>();
            if (p) { outPos = go->GetPosition(); return p; }
        }
        return nullptr;
    }

    // ─── Initialisation ─────────────────────────────────────────────────────

    void TDSEnemy::Start()
    {
        // État initial selon le contexte de spawn
        if (spawnedInHouse)
            SetState(EnemyState::Idle);
        else
            SetState(EnemyState::Patrol);

        BuildPatrolPoints();
    }

    void TDSEnemy::BuildPatrolPoints()
    {
        Maths::Vector2f origin = GetOwner()->GetPosition();

        // Points de patrouille : cherche des cases walkable autour du spawn
        patrolPoints.clear();
        patrolPoints.push_back(origin);

        if (!mapRef) return;

        // Génère 3 points de patrouille dans un rayon walkable
        float offsets[4][2] = { {150.f,0},{0,150.f},{-150.f,0},{0,-150.f} };
        for (auto& off : offsets)
        {
            Maths::Vector2f candidate = { origin.x + off[0], origin.y + off[1] };
            if (mapRef->IsWalkable(candidate.x, candidate.y))
                patrolPoints.push_back(candidate);
        }
    }

    // ─── State Machine ───────────────────────────────────────────────────────

    void TDSEnemy::SetState(EnemyState newState)
    {
        state = newState;
        stateTimer = 0.f;

        if (newState == EnemyState::Patrol)
            patrolIdx = 0;
    }

    bool TDSEnemy::CanSeePlayer(Maths::Vector2f playerPos) const
    {
        Maths::Vector2f myPos = GetOwner()->GetPosition();
        float dist = Dist(myPos, playerPos);
        if (dist > detectionRange) return false;

        // Raycast simplifié : vérifie 10 points sur la ligne de vue
        if (!mapRef) return true;
        for (int i = 1; i <= 10; i++)
        {
            float t = i / 10.f;
            float cx = myPos.x + (playerPos.x - myPos.x) * t;
            float cy = myPos.y + (playerPos.y - myPos.y) * t;
            if (!mapRef->IsWalkable(cx, cy))
                return false;
        }
        return true;
    }

    void TDSEnemy::UpdateIdle(float dt)
    {
        stateTimer += dt;

        Maths::Vector2f playerPos;
        Scene* scene = GetOwner()->GetScene();
        TDSPlayer* player = FindPlayer(scene, playerPos);
        if (!player) return;

        // Détection du joueur → Chase
        if (CanSeePlayer(playerPos))
        {
            lastKnownPlayerPos = playerPos;
            SetState(EnemyState::Chase);
        }

        // Après 5s d'idle → commence à patrouiller
        if (stateTimer > 5.f)
            SetState(EnemyState::Patrol);
    }

    void TDSEnemy::UpdatePatrol(float dt)
    {
        Maths::Vector2f playerPos;
        Scene* scene = GetOwner()->GetScene();
        TDSPlayer* player = FindPlayer(scene, playerPos);

        // Détection joueur → Chase
        if (player && CanSeePlayer(playerPos))
        {
            lastKnownPlayerPos = playerPos;
            SetState(EnemyState::Chase);
            return;
        }

        if (patrolPoints.empty()) return;

        Maths::Vector2f target = patrolPoints[patrolIdx];
        Maths::Vector2f myPos = GetOwner()->GetPosition();

        MoveToward(target, dt);

        // Arrivé au waypoint
        if (Dist(myPos, target) < 15.f)
        {
            patrolIdx = (patrolIdx + 1) % static_cast<int>(patrolPoints.size());
        }

        // Patrol Shooter : tire dans sa direction de marche
        if (type == TDSEnemyType::Patrol)
        {
            shootTimer += dt;
            if (shootTimer >= shootRate)
            {
                shootTimer = 0.f;
                Maths::Vector2f dir = Normalize({ target.x - myPos.x, target.y - myPos.y });
                ShootInDirection(dir);
            }
        }
    }

    void TDSEnemy::UpdateChase(float dt)
    {
        Maths::Vector2f playerPos;
        Scene* scene = GetOwner()->GetScene();
        TDSPlayer* player = FindPlayer(scene, playerPos);
        if (!player) { SetState(EnemyState::LostPlayer); return; }

        if (!CanSeePlayer(playerPos))
        {
            // A perdu le joueur de vue
            lostTimer = 0.f;
            SetState(EnemyState::LostPlayer);
            return;
        }

        lastKnownPlayerPos = playerPos;
        float dist = Dist(GetOwner()->GetPosition(), playerPos);

        if (dist <= attackRange)
            SetState(EnemyState::Attack);
        else
            MoveToward(playerPos, dt);

        // Mise à jour de l'angle
        Maths::Vector2f myPos = GetOwner()->GetPosition();
        angle = std::atan2(playerPos.y - myPos.y, playerPos.x - myPos.x) * 180.f / PI;
    }

    void TDSEnemy::UpdateAttack(float dt)
    {
        Maths::Vector2f playerPos;
        Scene* scene = GetOwner()->GetScene();
        TDSPlayer* player = FindPlayer(scene, playerPos);
        if (!player) { SetState(EnemyState::LostPlayer); return; }

        float dist = Dist(GetOwner()->GetPosition(), playerPos);

        if (!CanSeePlayer(playerPos))
        {
            SetState(EnemyState::LostPlayer);
            return;
        }

        // Trop loin → rechasse
        if (dist > attackRange * 1.3f)
        {
            SetState(EnemyState::Chase);
            return;
        }

        // Mise à jour angle
        Maths::Vector2f myPos = GetOwner()->GetPosition();
        angle = std::atan2(playerPos.y - myPos.y, playerPos.x - myPos.x) * 180.f / PI;

        // Chaser : se jette dessus (déjà géré par collision dans TDSCollision)
        if (type == TDSEnemyType::Chaser)
        {
            MoveToward(playerPos, dt);
        }
        else
        {
            // Shooter / Tank / Patrol : reste en place et tire
            shootTimer += dt;
            if (shootTimer >= shootRate)
            {
                shootTimer = 0.f;
                ShootAtPlayer(playerPos);
            }
        }
    }

    void TDSEnemy::UpdateLostPlayer(float dt)
    {
        lostTimer += dt;

        // Va à la dernière position connue du joueur
        Maths::Vector2f myPos = GetOwner()->GetPosition();
        float dist = Dist(myPos, lastKnownPlayerPos);

        if (dist > 20.f)
            MoveToward(lastKnownPlayerPos, dt);

        // Vérifie si le joueur est à nouveau visible
        Maths::Vector2f playerPos;
        Scene* scene = GetOwner()->GetScene();
        TDSPlayer* player = FindPlayer(scene, playerPos);
        if (player && CanSeePlayer(playerPos))
        {
            lastKnownPlayerPos = playerPos;
            SetState(EnemyState::Chase);
            return;
        }

        // Après 4s sans retrouver le joueur → retour patrouille
        if (lostTimer > 4.f)
            SetState(EnemyState::Patrol);
    }

    // ─── Mouvement avec collision mur ────────────────────────────────────────

    void TDSEnemy::MoveToward(Maths::Vector2f target, float dt)
    {
        Maths::Vector2f myPos = GetOwner()->GetPosition();
        Maths::Vector2f dir = Normalize({ target.x - myPos.x, target.y - myPos.y });
        MoveWithCollision({ dir.x * speed * dt, dir.y * speed * dt }, dt);
        angle = std::atan2(dir.y, dir.x) * 180.f / PI;
    }

    void TDSEnemy::MoveWithCollision(Maths::Vector2f delta, float dt)
    {
        if (!mapRef)
        {
            Maths::Vector2f p = GetOwner()->GetPosition();
            GetOwner()->SetPosition({ p.x + delta.x, p.y + delta.y });
            return;
        }

        Maths::Vector2f pos = GetOwner()->GetPosition();
        Maths::Vector2f next = pos;

        // Axe X
        float checkX = delta.x > 0 ? pos.x + delta.x + radius : pos.x + delta.x - radius;
        if (mapRef->IsWalkable(checkX, pos.y))
            next.x += delta.x;
        else
        {
            // Glissement : essaie un léger décalage vertical
            if (mapRef->IsWalkable(checkX, pos.y - radius * 0.5f) ||
                mapRef->IsWalkable(checkX, pos.y + radius * 0.5f))
                next.x += delta.x * 0.5f;
        }

        // Axe Y
        float checkY = delta.y > 0 ? next.y + delta.y + radius : next.y + delta.y - radius;
        if (mapRef->IsWalkable(next.x, checkY))
            next.y += delta.y;
        else
        {
            if (mapRef->IsWalkable(next.x - radius * 0.5f, checkY) ||
                mapRef->IsWalkable(next.x + radius * 0.5f, checkY))
                next.y += delta.y * 0.5f;
        }

        GetOwner()->SetPosition(next);
    }

    // ─── Tir ─────────────────────────────────────────────────────────────────

    void TDSEnemy::ShootAtPlayer(Maths::Vector2f playerPos)
    {
        Maths::Vector2f myPos = GetOwner()->GetPosition();
        Maths::Vector2f dir = Normalize({ playerPos.x - myPos.x, playerPos.y - myPos.y });

        int   count = (type == TDSEnemyType::Tank) ? 5 : 1;
        float spread = (type == TDSEnemyType::Tank) ? 15.f : 0.f;
        Scene* scene = GetOwner()->GetScene();
        auto* map = mapRef;

        for (int i = 0; i < count; i++)
        {
            float baseAngle = std::atan2(dir.y, dir.x);
            float offset = count > 1 ? (i - count / 2) * spread * PI / 180.f : 0.f;
            float a = baseAngle + offset;
            Maths::Vector2f d = { std::cos(a), std::sin(a) };

            static int eid = 0;
            TowerDefence::SpawnQueue::Get().Push([scene, myPos, d, map, eid_val = eid++]()
                {
                    GameObject* obj = scene->CreateGameObject("EBullet_" + std::to_string(eid_val));
                    obj->SetPosition(myPos);
                    auto* b = obj->CreateComponent<TDSBullet>();
                    b->direction = d;
                    b->speed = 220.f;
                    b->isEnemy = true;
                    b->radius = 6.f;
                    b->damage = 1.f;
                    b->mapRef = map;
                });
        }
    }

    void TDSEnemy::ShootInDirection(Maths::Vector2f dir)
    {
        Maths::Vector2f myPos = GetOwner()->GetPosition();
        Scene* scene = GetOwner()->GetScene();
        auto* map = mapRef;

        static int pid = 0;
        TowerDefence::SpawnQueue::Get().Push([scene, myPos, dir, map, pid_val = pid++]()
            {
                GameObject* obj = scene->CreateGameObject("PBullet_" + std::to_string(pid_val));
                obj->SetPosition(myPos);
                auto* b = obj->CreateComponent<TDSBullet>();
                b->direction = dir;
                b->speed = 250.f;
                b->isEnemy = true;
                b->radius = 6.f;
                b->damage = 1.f;
                b->mapRef = map;
            });
    }

    // ─── Update principal ────────────────────────────────────────────────────

    void TDSEnemy::TakeDamage(float dmg)
    {
        if (dead) return;
        hp -= dmg;
        hitFlash = 0.15f;
        if (hp <= 0.f)
        {
            dead = true;
            TDSGameState::Get().score += score;
        }
    }

    void TDSEnemy::Update(float dt)
    {
        if (dead || done || TDSGameState::Get().gameOver) return;
        if (hitFlash > 0.f) hitFlash -= dt;

        switch (state)
        {
        case EnemyState::Idle:       UpdateIdle(dt);       break;
        case EnemyState::Patrol:     UpdatePatrol(dt);     break;
        case EnemyState::Chase:      UpdateChase(dt);      break;
        case EnemyState::Attack:     UpdateAttack(dt);     break;
        case EnemyState::LostPlayer: UpdateLostPlayer(dt); break;
        }
    }

       void TDSEnemy::Render(sf::RenderWindow* window)
    {
        if (dead || done) return;
        Maths::Vector2f pos = GetOwner()->GetPosition();


        Texture* activeTex = texture;
        if (textureHold && (state == EnemyState::Chase || state == EnemyState::Attack))
            activeTex = textureHold;


        // Couleur selon type
        sf::Color baseColor =
            type == TDSEnemyType::Chaser ? sf::Color(220, 60, 60) :
            type == TDSEnemyType::Shooter ? sf::Color(220, 140, 40) :
            type == TDSEnemyType::Tank ? sf::Color(160, 40, 200) :
            sf::Color(40, 160, 200);  // Patrol

        // Flash rouge si touché
        if (hitFlash > 0.f)
            baseColor = sf::Color(255, 255, 255);

        if (activeTex)
        {
            const sf::Texture& tex = activeTex  ->GetTexture();
            sf::Sprite sprite(tex);
            sprite.setOrigin({ tex.getSize().x / 2.f, tex.getSize().y / 2.f });
            sprite.setPosition({ pos.x, pos.y });
            float s = (radius * 2.f) / static_cast<float>(tex.getSize().x);
            sprite.setScale({ s, s });
           sprite.setRotation(sf::degrees(angle - 90.f)); 
            sprite.setColor(hitFlash > 0.f ? sf::Color(255, 180, 180) : sf::Color::White);
            window->draw(sprite);
        }
        else
        {
            sf::CircleShape body(radius);
            body.setOrigin({ radius, radius });
            body.setPosition({ pos.x, pos.y });
            body.setFillColor(baseColor);
            body.setOutlineColor(sf::Color::White);
            body.setOutlineThickness(2.f);
            window->draw(body);

            // Indicateur d'état (petit cercle)
            sf::Color stateColor =
                state == EnemyState::Idle ? sf::Color(100, 100, 100) :
                state == EnemyState::Patrol ? sf::Color(80, 200, 80) :
                state == EnemyState::Chase ? sf::Color(255, 200, 0) :
                state == EnemyState::Attack ? sf::Color(255, 50, 50) :
                sf::Color(100, 100, 255);
            sf::CircleShape dot(5.f);
            dot.setOrigin({ 5.f, 5.f });
            dot.setPosition({ pos.x, pos.y - radius - 8.f });
            dot.setFillColor(stateColor);
            window->draw(dot);
        }

        // Barre de vie
        float barW = radius * 2.f;
        float barX = pos.x - radius;
        float barY = pos.y - radius - 16.f;
        sf::RectangleShape bgBar({ barW, 5.f });
        bgBar.setPosition({ barX, barY });
        bgBar.setFillColor(sf::Color(60, 20, 20));
        window->draw(bgBar);
        float ratio = std::max(0.f, hp / maxHp);
        sf::RectangleShape hpBar({ barW * ratio, 5.f });
        hpBar.setPosition({ barX, barY });
        hpBar.setFillColor(sf::Color(80, 220, 80));
        window->draw(hpBar);
    }

    void TDSEnemy::Present()
    {
        if (dead || done) GetOwner()->MarkForDeletion();
    }

}