#pragma once
#include "Core/Component.h"

namespace TowerDefense2 {

    enum class SpawnerState { SPAWNING, PAUSING, DONE };

    class EnemySpawnerT : public Component {
    public:
        EnemySpawnerT() = default;
        virtual ~EnemySpawnerT() = default;

        void Awake() override;
        void Update(float _delta_time) override;

        int  GetCurrentWave()  const { return m_currentWave; }
        int  GetTotalWaves()   const { return m_totalWaves; }
        bool IsAllWavesDone()  const { return m_state == SpawnerState::DONE; }

    private:
        void SpawnNext();

        SpawnerState m_state = SpawnerState::SPAWNING;
        float        m_timer = 0.0f;
        int          m_currentWave = 0;
        int          m_enemyIndex = 0;
        int          m_totalWaves = 0;

        const float SPAWN_INTERVAL = 1.0f;
        const float WAVE_PAUSE = 5.0f;
    };

}