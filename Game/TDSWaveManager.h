#pragma once
#include "Core/Component.h"
#include "TDSEnemy.h"
#include <vector>

namespace TopDown {

    struct EnemySpawn
    {
        float        x;
        float        y;
        TDSEnemyType type;
        float        hp;
        float        speed;
        bool         inHouse = false;
    };

    class TDSWaveManager : public Component
    {
    public:
        void Start()          override;
        void Update(float dt) override;
        void Present()        override;

    private:

        Texture* texStand = nullptr;
        Texture* texHold = nullptr;
        Texture* texSoldier = nullptr;
        Texture* texSoldierGun = nullptr;
        Texture* texBossStand = nullptr; 
        Texture* texBossMachine = nullptr;   
        Texture* texBullet = nullptr;

        void BuildWaves();
        bool AllEnemiesAndBossDead() const;

        std::vector<std::vector<EnemySpawn>> waves;

        int   currentWave = 0;
        int   spawnIdx = 0;
        float spawnTimer = 0.f;
        float spawnInterval = 0.7f;
        float waveDelay = 5.f;
        float waveTimer = 0.f;
        bool  waitingNext = false;
        bool  done = false;
        bool  bossSpawned = false;
        int   pendingSpawn = -1;
        bool  pendingBoss = false;

        class Texture* enemyTex = nullptr;
        class TDSMap* mapRef = nullptr;
    };

}