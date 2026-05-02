#pragma once
#include "Core/Component.h"
#include "TDSEnemy.h"
#include "TDSMap.h"
#include <vector>

namespace TopDown {

    struct EnemySpawn
    {
        TDSEnemyType type;
        float        hp;
        float        speed;
    };

    class TDSWaveManager : public Component
    {
    public:
        void Start()          override;
        void Update(float dt) override;
        void Present()        override;

    private:
        void BuildWaves();
        bool AllEnemiesDead() const;

        
        void SpawnEnemy(const EnemySpawn& sp);

        std::vector<std::vector<EnemySpawn>> m_waves;

        int   m_currentWave = 0;
        int   m_spawnIdx = 0;
        float m_spawnTimer = 0.f;
        float m_spawnInterval = 1.0f;
        float m_waveDelay = 4.f;
        float m_waveTimer = 0.f;
        bool  m_waitingNext = false;
        bool  m_done = false;

        int   m_pendingSpawn = -1;

        // Ref vers la map pour recuperer les spawn points
        TDSMap* m_mapRef = nullptr;

        class Texture* m_meleeTexture = nullptr;
        class Texture* m_rangedTexture = nullptr;
    };

}