#pragma once
#include "Core/Component.h"
#include "TDSEnemy.h"
#include <vector>

namespace TopDown {

    struct EnemySpawn
    {
        float           x;
        float           y;
        TDSEnemyType    type;
        float           hp;
        float           speed;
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

        std::vector<std::vector<EnemySpawn>> waves;

        int   currentWave = 0;
        int   spawnIdx = 0;
        float spawnTimer = 0.f;
        float spawnInterval = 1.0f;
        float waveDelay = 4.f;
        float waveTimer = 0.f;
        bool  waitingNext = false;
        bool  done = false;

        int   pendingSpawn = -1;

        class Texture* enemyTex = nullptr;
        class Texture* tankTex = nullptr;
    };

}