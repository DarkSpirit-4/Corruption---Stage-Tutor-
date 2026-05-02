#include "TDSWaveManager.h"
#include "TDSGameState.h"
#include "SpawnQueue.h"
#include "Core/GameObject.h"
#include "Core/Scene.h"
#include "Engine.h"
#include "ModuleManager.h"
#include "Modules/AssetsModule.h"
#include "Assets/Texture.h"
#include "TDSPlayer.h"
#include <cstdlib>
#include <ctime>
#include <algorithm>

namespace TopDown {

    // =======================================================================
    //  BuildWaves : definition des vagues (type + stats uniquement)
    //  La position et l'etat initial sont choisis dynamiquement au spawn.
    // =======================================================================

    void TDSWaveManager::BuildWaves()
    {
        // --- Vague 1 : Melee + 2 Ranged pour voir les deux types des le debut ---
        std::vector<EnemySpawn> w1;
        w1.push_back({ TDSEnemyType::Melee,  2.f, 85.f });
        w1.push_back({ TDSEnemyType::Melee,  2.f, 85.f });
        w1.push_back({ TDSEnemyType::Melee,  2.f, 85.f });
        w1.push_back({ TDSEnemyType::Ranged, 3.f, 50.f });
        w1.push_back({ TDSEnemyType::Ranged, 3.f, 50.f });
        m_waves.push_back(w1);

        // --- Vague 2 : Melee + Ranged plus nombreux ---
        std::vector<EnemySpawn> w2;
        w2.push_back({ TDSEnemyType::Melee,  3.f,  95.f });
        w2.push_back({ TDSEnemyType::Melee,  3.f,  95.f });
        w2.push_back({ TDSEnemyType::Melee,  3.f,  95.f });
        w2.push_back({ TDSEnemyType::Melee,  3.f,  95.f });
        w2.push_back({ TDSEnemyType::Ranged, 4.f,  50.f });
        w2.push_back({ TDSEnemyType::Ranged, 4.f,  50.f });
        w2.push_back({ TDSEnemyType::Ranged, 4.f,  50.f });
        m_waves.push_back(w2);

        // --- Vague 3 : Mix dense et agressif ---
        std::vector<EnemySpawn> w3;
        w3.push_back({ TDSEnemyType::Melee,  4.f, 110.f });
        w3.push_back({ TDSEnemyType::Melee,  4.f, 110.f });
        w3.push_back({ TDSEnemyType::Melee,  4.f, 110.f });
        w3.push_back({ TDSEnemyType::Melee,  4.f, 110.f });
        w3.push_back({ TDSEnemyType::Ranged, 5.f,  45.f });
        w3.push_back({ TDSEnemyType::Ranged, 5.f,  45.f });
        w3.push_back({ TDSEnemyType::Ranged, 5.f,  45.f });
        w3.push_back({ TDSEnemyType::Ranged, 5.f,  45.f });
        m_waves.push_back(w3);
    }

    // =======================================================================
    //  Start
    // =======================================================================

    void TDSWaveManager::Start()
    {
        std::srand(static_cast<unsigned>(std::time(nullptr)));

        BuildWaves();
        TDSGameState::Get().wave = 1;

        // Recuperation de la map
        Scene* scene = GetOwner()->GetScene();
        for (const auto& go : scene->GetGameObjects())
        {
            m_mapRef = go->GetComponent<TDSMap>();
            if (m_mapRef) break;
        }

        auto* assets = Engine::GetInstance()->GetModuleManager()->GetModule<AssetsModule>();
        m_meleeTexture = assets->LoadAsset<Texture>("enemy.png");
        m_rangedTexture = assets->LoadAsset<Texture>("enemy.png");
    }

    // =======================================================================
    //  SpawnEnemy : choisit un spawn point aleatoire et configure l'ennemi
    // =======================================================================

    void TDSWaveManager::SpawnEnemy(const EnemySpawn& sp)
    {
        if (!m_mapRef) return;

        const auto& allPoints = m_mapRef->GetSpawnPoints();
        if (allPoints.empty()) return;

        // Trouver la position du joueur pour spawner a une distance raisonnable
        Maths::Vector2f playerPos;
        playerPos.x = 0.f;
        playerPos.y = 0.f;
        bool foundPlayer = false;
        Scene* sceneRef = GetOwner()->GetScene();
        for (const auto& go : sceneRef->GetGameObjects())
        {
            if (go->IsMarkedForDeletion()) continue;
            auto* p = go->GetComponent<TDSPlayer>();
            if (p) { playerPos = go->GetPosition(); foundPlayer = true; break; }
        }

        // Distance de spawn : ni trop pres (< 200px) ni trop loin (> 600px)
        constexpr float MIN_SPAWN_DIST = 200.f;
        constexpr float MAX_SPAWN_DIST = 600.f;

        // Preference de zone : Melee -> couloir, Ranged -> maison
        TDSZoneType preferredZone = (sp.type == TDSEnemyType::Melee)
            ? TDSZoneType::Corridor
            : TDSZoneType::Room;

        // 1er pass : zone preferee + bonne distance
        std::vector<const TDSSpawnPoint*> candidates;
        for (const auto& pt : allPoints)
        {
            if (pt.zone != preferredZone) continue;
            if (foundPlayer)
            {
                float dx = pt.position.x - playerPos.x;
                float dy = pt.position.y - playerPos.y;
                float d = std::sqrt(dx * dx + dy * dy);
                if (d < MIN_SPAWN_DIST || d > MAX_SPAWN_DIST) continue;
            }
            candidates.push_back(&pt);
        }

        // 2e pass fallback : n'importe quelle zone + bonne distance
        if (candidates.empty())
        {
            for (const auto& pt : allPoints)
            {
                if (!foundPlayer) { candidates.push_back(&pt); continue; }
                float dx = pt.position.x - playerPos.x;
                float dy = pt.position.y - playerPos.y;
                float d = std::sqrt(dx * dx + dy * dy);
                if (d >= MIN_SPAWN_DIST && d <= MAX_SPAWN_DIST)
                    candidates.push_back(&pt);
            }
        }

        // 3e pass fallback ultime : n'importe quel point
        if (candidates.empty())
            for (const auto& pt : allPoints)
                candidates.push_back(&pt);

        const TDSSpawnPoint* chosen = candidates[std::rand() % candidates.size()];

        // Copie pour la lambda
        Maths::Vector2f          spawnPos = chosen->position;
        TDSZoneType              zone = chosen->zone;
        std::vector<Maths::Vector2f> patrol = chosen->patrolPoints;
        TDSEnemyType             enemyType = sp.type;
        float                    enemyHp = sp.hp;
        float                    enemySpeed = sp.speed;
        Texture* tex = (enemyType == TDSEnemyType::Melee) ? m_meleeTexture : m_rangedTexture;
        Scene* scene = GetOwner()->GetScene();

        static int eid = 0;
        TowerDefence::SpawnQueue::Get().Push([scene, spawnPos, zone, patrol,
            enemyType, enemyHp, enemySpeed, tex, eid_val = eid++]()
            {
                GameObject* obj = scene->CreateGameObject("Enemy_" + std::to_string(eid_val));
                obj->SetPosition(spawnPos);

                auto* e = obj->CreateComponent<TDSEnemy>();
                e->type = enemyType;
                e->hp = enemyHp;
                e->maxHp = enemyHp;
                e->speed = enemySpeed;
                e->texture = tex;

                // Ajustements par type
                if (enemyType == TDSEnemyType::Melee)
                {
                    e->radius = 18.f;
                    e->score = 100;
                    e->detectionRange = 180.f;
                    e->attackRange = 28.f;
                }
                else  // Ranged
                {
                    e->radius = 20.f;
                    e->score = 150;
                    e->detectionRange = 260.f;
                    e->shootRange = 220.f;
                }

                // Waypoints de patrouille (couloir uniquement)
                e->patrolPoints = patrol;

                // Etat initial selon la zone de spawn
                EnemyState initState = (zone == TDSZoneType::Room)
                    ? EnemyState::Idle
                    : EnemyState::Patrol;
                e->SetInitialState(initState);
            });
    }

    // =======================================================================
    //  AllEnemiesDead
    // =======================================================================

    bool TDSWaveManager::AllEnemiesDead() const
    {
        Scene* scene = GetOwner()->GetScene();
        for (const auto& go : scene->GetGameObjects())
        {
            if (go->IsMarkedForDeletion()) continue;
            auto* e = go->GetComponent<TDSEnemy>();
            if (e && !e->IsDead()) return false;
        }
        return true;
    }

    // =======================================================================
    //  Update : gestion des vagues
    // =======================================================================

    void TDSWaveManager::Update(float dt)
    {
        if (m_done || TDSGameState::Get().gameOver) return;

        if (m_waitingNext)
        {
            if (!AllEnemiesDead()) return;
            m_waveTimer += dt;
            if (m_waveTimer < m_waveDelay) return;
            m_waveTimer = 0.f;
            m_waitingNext = false;
            m_currentWave++;
            m_spawnIdx = 0;
            m_spawnTimer = 0.f;
            TDSGameState::Get().wave = m_currentWave + 1;
        }

        if (m_currentWave >= static_cast<int>(m_waves.size()))
        {
            if (AllEnemiesDead())
            {
                m_done = true;
                TDSGameState::Get().victory = true;
            }
            return;
        }

        const auto& wave = m_waves[m_currentWave];
        if (m_spawnIdx < static_cast<int>(wave.size()))
        {
            m_spawnTimer += dt;
            if (m_spawnTimer >= m_spawnInterval)
            {
                m_spawnTimer = 0.f;
                m_pendingSpawn = m_spawnIdx++;
            }
        }
        else if (!m_waitingNext)
        {
            if (m_currentWave < static_cast<int>(m_waves.size()) - 1)
                m_waitingNext = true;
            else if (AllEnemiesDead())
            {
                m_done = true;
                TDSGameState::Get().victory = true;
            }
        }
    }

    void TDSWaveManager::Present()
    {
        if (m_pendingSpawn < 0) return;
        int idx = m_pendingSpawn;
        m_pendingSpawn = -1;

        if (m_currentWave >= static_cast<int>(m_waves.size())) return;
        const auto& wave = m_waves[m_currentWave];
        if (idx >= static_cast<int>(wave.size())) return;

        SpawnEnemy(wave[idx]);
    }

}