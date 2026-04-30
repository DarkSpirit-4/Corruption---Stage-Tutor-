#include "TDSWaveManager.h"
#include "TDSGameState.h"
#include "SpawnQueue.h"
#include "Core/GameObject.h"
#include "Core/Scene.h"
#include "Engine.h"
#include "ModuleManager.h"
#include "Modules/AssetsModule.h"
#include "Assets/Texture.h"

namespace TopDown {

    void TDSWaveManager::BuildWaves()
    {
        // Vague 1 — Chasers simples
        std::vector<EnemySpawn> w1;
        for (int i = 0; i < 6; i++)
            w1.push_back({ 120.f + i * 140.f, -50.f, TDSEnemyType::Chaser, 2.f, 90.f });
        waves.push_back(w1);

        // Vague 2 — Chasers + Shooters
        std::vector<EnemySpawn> w2;
        for (int i = 0; i < 4; i++)
            w2.push_back({ 150.f + i * 200.f, -50.f, TDSEnemyType::Chaser,  3.f, 100.f });
        w2.push_back({ 300.f, -50.f, TDSEnemyType::Shooter, 4.f, 40.f });
        w2.push_back({ 700.f, -50.f, TDSEnemyType::Shooter, 4.f, 40.f });
        waves.push_back(w2);

        // Vague 3 — Tout
        std::vector<EnemySpawn> w3;
        for (int i = 0; i < 4; i++)
            w3.push_back({ 100.f + i * 220.f, -50.f, TDSEnemyType::Chaser,  3.f, 110.f });
        w3.push_back({ 200.f, -50.f, TDSEnemyType::Shooter, 5.f, 35.f });
        w3.push_back({ 500.f, -50.f, TDSEnemyType::Tank,    12.f, 25.f });
        w3.push_back({ 800.f, -50.f, TDSEnemyType::Shooter, 5.f, 35.f });
        waves.push_back(w3);
    }

    void TDSWaveManager::Start()
    {
        BuildWaves();
        TDSGameState::Get().wave = 1;

        auto* assets = Engine::GetInstance()->GetModuleManager()->GetModule<AssetsModule>();
        enemyTex = assets->LoadAsset<Texture>("enemy.png");
        tankTex = assets->LoadAsset<Texture>("enemy.png"); // même sprite, teinte différente
    }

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

    void TDSWaveManager::Update(float dt)
    {
        if (done || TDSGameState::Get().gameOver) return;

        if (waitingNext)
        {
            if (!AllEnemiesDead()) return;
            waveTimer += dt;
            if (waveTimer < waveDelay) return;
            waveTimer = 0.f;
            waitingNext = false;
            currentWave++;
            spawnIdx = 0;
            spawnTimer = 0.f;
            TDSGameState::Get().wave = currentWave + 1;
        }

        if (currentWave >= static_cast<int>(waves.size()))
        {
            if (AllEnemiesDead())
            {
                done = true;
                TDSGameState::Get().victory = true;
            }
            return;
        }

        const auto& wave = waves[currentWave];
        if (spawnIdx < static_cast<int>(wave.size()))
        {
            spawnTimer += dt;
            if (spawnTimer >= spawnInterval)
            {
                spawnTimer = 0.f;
                pendingSpawn = spawnIdx++;
            }
        }
        else if (!waitingNext)
        {
            if (currentWave < static_cast<int>(waves.size()) - 1)
                waitingNext = true;
            else if (AllEnemiesDead())
            {
                done = true;
                TDSGameState::Get().victory = true;
            }
        }
    }

    void TDSWaveManager::Present()
    {
        if (pendingSpawn < 0) return;
        int idx = pendingSpawn;
        pendingSpawn = -1;

        if (currentWave >= static_cast<int>(waves.size())) return;
        const auto& wave = waves[currentWave];
        if (idx >= static_cast<int>(wave.size())) return;

        const EnemySpawn& sp = wave[idx];
        Scene* scene = GetOwner()->GetScene();

        static int eid = 0;
        TowerDefence::SpawnQueue::Get().Push([scene, sp, this, eid_val = eid++]()
            {
                GameObject* obj = scene->CreateGameObject("Enemy_" + std::to_string(eid_val));
                obj->SetPosition({ sp.x, sp.y });
                auto* e = obj->CreateComponent<TDSEnemy>();
                e->type = sp.type;
                e->hp = sp.hp;
                e->maxHp = sp.hp;
                e->speed = sp.speed;
                e->radius = (sp.type == TDSEnemyType::Tank) ? 28.f : 20.f;
                e->score = (sp.type == TDSEnemyType::Tank) ? 300
                    : (sp.type == TDSEnemyType::Shooter) ? 150 : 100;
                e->texture = enemyTex;
            });
    }

}