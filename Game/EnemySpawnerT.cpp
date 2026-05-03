#include "EnemySpawnerT.h"
#include "TD2WaveData.h"
#include "TD2GameState.h"
#include "EnemyT.h"
#include "Engine.h"
#include "Modules/AssetsModule.h"
#include "Core/Scene.h"
#include "Components/SpriteRenderer.h"
#include <iostream>
#include <string>

namespace TowerDefense2 {

    struct EnemyStats {
        float speed;
        int hp;
        float scaleXY;
        std::string texPath;
    };

    static EnemyStats GetStats(EnemyType type)
    {
        switch (type) {
        case EnemyType::TANK:
            return { 50.f, 8, 0.8f, "towerDefense_tile246.png" };

        case EnemyType::PLANE:
            return { 250.f, 6, 0.9f, "towerDefense_tile271.png" };

        case EnemyType::BOSS:
            return { 25.f, 25, 1.2f, "scifiUnit_21.png" };

        default:
            return { 100.f, 3, 0.7f, "towerDefense_tile245.png" };
        }
    }

    static std::string TypeName(EnemyType type)
    {
        switch (type) {
        case EnemyType::TANK:  return "Tank";
        case EnemyType::PLANE: return "Avion";
        case EnemyType::BOSS:  return "SuperTank";
        default:               return "Scout";
        }
    }


    void EnemySpawnerT::Awake()
    {
        m_totalWaves = static_cast<int>(TD2_WAVES.size());
        m_currentWave = 0;
        m_enemyIndex = 0;
        m_timer = 0.0f;
        m_state = SpawnerState::SPAWNING;

        auto& gs = TD2GameState::Get();
        gs.currentWave = 1;
        gs.totalWaves = m_totalWaves;
        gs.enemiesAlive = 0;
        gs.gameOver = false;
        gs.victory = false;

        std::cout << "[Spawner] " << m_totalWaves << " vagues initialisees." << std::endl;
    }

    void EnemySpawnerT::Update(const float _dt)
    {
        auto& gs = TD2GameState::Get();

        if (m_state == SpawnerState::DONE)
            return;

        if (gs.gameOver || gs.victory)
            return;

        m_timer += _dt;

        if (m_state == SpawnerState::SPAWNING)
        {
            const WaveDefinition& wave = TD2_WAVES[m_currentWave];


            // SPAWN ENNEMIS
            if (m_enemyIndex < (int)wave.enemies.size())
            {
                if (m_timer >= 1.0f)
                {
                    m_timer = 0.0f;
                    SpawnNext();
                    m_enemyIndex++;
                }
            }

            // FIN DE VAGUE
            else if (gs.enemiesAlive <= 0)
            {
                m_currentWave++;


                // FIN DU JEU
                if (m_currentWave >= m_totalWaves)
                {
                    m_state = SpawnerState::DONE;

                    gs.victory = true;

                    std::cout << "[Spawner] VICTOIRE - toutes les vagues terminees !" << std::endl;
                }


                // VAGUE SUIVANTE
                else
                {
                    m_state = SpawnerState::PAUSING;
                    m_enemyIndex = 0;
                    m_timer = 0.0f;

                    gs.currentWave = m_currentWave + 1;

                    std::cout << "[Spawner] Vague terminee - pause avant vague "
                        << gs.currentWave << std::endl;
                }
            }
        }
        else if (m_state == SpawnerState::PAUSING)
        {
            if (m_timer < 5.0f)
                return;

            m_timer = 0.0f;
            m_state = SpawnerState::SPAWNING;

            std::cout << "[Spawner] === Vague " << (m_currentWave + 1) << " ===" << std::endl;
        }
    }


    void EnemySpawnerT::SpawnNext()
    {
        Scene* scene = GetOwner()->GetScene();
        if (!scene) return;

        EnemyType type = TD2_WAVES[m_currentWave].enemies[m_enemyIndex];
        EnemyStats stats = GetStats(type);

        std::string name = "Enemy_" + TypeName(type)
            + "_W" + std::to_string(m_currentWave + 1)
            + "_" + std::to_string(m_enemyIndex);

        GameObject* enemy = scene->CreateGameObject(name);
        if (!enemy) return;

        enemy->SetPosition(Maths::Vector2f(32.0f, 224.0f));
        enemy->SetScale(Maths::Vector2f(stats.scaleXY, stats.scaleXY));

        EnemyT* comp = enemy->CreateComponent<EnemyT>();
        comp->SetStats(stats.speed, stats.hp, type);

        auto* assets = Engine::GetInstance()
            ->GetModuleManager()
            ->GetModule<AssetsModule>();

        if (assets)
        {
            Texture* tex = assets->LoadAsset<Texture>(stats.texPath);

            if (!tex)
                tex = assets->LoadAsset<Texture>("towerDefense_tile222.png");

            if (tex)
                enemy->CreateComponent<SpriteRenderer>(tex);
        }

        std::cout << "[Spawner] Vague " << (m_currentWave + 1)
            << " | " << TypeName(type)
            << " (" << (m_enemyIndex + 1) << "/"
            << TD2_WAVES[m_currentWave].enemies.size() << ")"
            << std::endl;
    }

}