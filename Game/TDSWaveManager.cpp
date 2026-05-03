#include "TDSWaveManager.h"
#include "TDSBoss.h"
#include "TDSGameState.h"
#include "TDSMap.h"
#include "SpawnQueue.h"
#include "Core/GameObject.h"
#include "Core/Scene.h"
#include "Engine.h"
#include "ModuleManager.h"
#include "Modules/AssetsModule.h"
#include "Assets/Texture.h"
#include "TDSEnemy.h"
#include <cstdlib>
#include <ctime>

namespace TopDown {

    // ─── Points de spawn ────────────────────────────────────────────────────

    static const Maths::Vector2f CORRIDOR_SPAWNS[] = {
        {  128.f,  128.f }, {  448.f,  128.f }, {  768.f,  128.f },
        { 1088.f,  128.f }, { 1408.f,  128.f },
        {  128.f,  448.f }, {  448.f,  448.f }, {  768.f,  448.f },
        { 1088.f,  448.f }, { 1408.f,  448.f },
        {  128.f,  768.f }, {  448.f,  768.f }, {  768.f,  768.f },
        { 1088.f,  768.f }, { 1408.f,  768.f },
        {  128.f, 1088.f }, {  448.f, 1088.f }, {  768.f, 1088.f },
        { 1088.f, 1088.f }, { 1408.f, 1088.f },
    };
    static constexpr int NB_CORRIDOR = 20;

    static const Maths::Vector2f HOUSE_SPAWNS[] = {
        {  230.f,  310.f }, {  310.f,  310.f }, {  350.f,  280.f },
        {  750.f,  310.f }, {  830.f,  310.f }, {  870.f,  280.f },
        {  230.f,  700.f }, {  310.f,  700.f }, {  350.f,  740.f },
        {  750.f,  700.f }, {  830.f,  700.f }, {  870.f,  740.f },
        {  650.f, 1400.f }, {  750.f, 1400.f }, {  850.f, 1400.f },
        {  230.f, 1100.f }, {  310.f, 1100.f },
    };
    static constexpr int NB_HOUSE = 17;

    // ─── Helper ─────────────────────────────────────────────────────────────

    static Maths::Vector2f RandCorridor()
    {
        return CORRIDOR_SPAWNS[std::rand() % NB_CORRIDOR];
    }
    static Maths::Vector2f RandHouse()
    {
        return HOUSE_SPAWNS[std::rand() % NB_HOUSE];
    }

    // ─── BuildWaves ─────────────────────────────────────────────────────────

    void TDSWaveManager::BuildWaves()
    {
        std::srand(static_cast<unsigned>(std::time(nullptr)));

        // ── Vague 1 : 10 ennemis ──────────────────────────────────────────
        // Chasers couloirs + Patrol couloirs + 2 Shooters maison
        std::vector<EnemySpawn> w1;
        for (int i = 0; i < 5; i++)
        {
            auto sp = RandCorridor();
            w1.push_back({ sp.x, sp.y, TDSEnemyType::Chaser, 2.f, 90.f, false });
        }
        for (int i = 0; i < 3; i++)
        {
            auto sp = RandCorridor();
            w1.push_back({ sp.x, sp.y, TDSEnemyType::Patrol, 2.f, 70.f, false });
        }
        for (int i = 0; i < 2; i++)
        {
            auto sp = RandHouse();
            w1.push_back({ sp.x, sp.y, TDSEnemyType::Shooter, 3.f, 50.f, true });
        }
        waves.push_back(w1);

        // ── Vague 2 : 15 ennemis ──────────────────────────────────────────
        // Chasers rapides + Shooters maison + Patrol + 1 Tank couloir
        std::vector<EnemySpawn> w2;
        for (int i = 0; i < 6; i++)
        {
            auto sp = RandCorridor();
            w2.push_back({ sp.x, sp.y, TDSEnemyType::Chaser, 3.f, 110.f, false });
        }
        for (int i = 0; i < 4; i++)
        {
            auto sp = RandHouse();
            w2.push_back({ sp.x, sp.y, TDSEnemyType::Shooter, 4.f, 50.f, true });
        }
        for (int i = 0; i < 3; i++)
        {
            auto sp = RandCorridor();
            w2.push_back({ sp.x, sp.y, TDSEnemyType::Patrol, 3.f, 80.f, false });
        }
        {
            auto sp = RandCorridor();
            w2.push_back({ sp.x, sp.y, TDSEnemyType::Tank, 10.f, 35.f, false });
        }
        {
            auto sp = RandHouse();
            w2.push_back({ sp.x, sp.y, TDSEnemyType::Tank, 10.f, 30.f, true });
        }
        waves.push_back(w2);

        // ── Vague 3 : 20 ennemis + BOSS ───────────────────────────────────
        std::vector<EnemySpawn> w3;
        for (int i = 0; i < 7; i++)
        {
            auto sp = RandCorridor();
            w3.push_back({ sp.x, sp.y, TDSEnemyType::Chaser, 4.f, 120.f, false });
        }
        for (int i = 0; i < 5; i++)
        {
            auto sp = RandHouse();
            w3.push_back({ sp.x, sp.y, TDSEnemyType::Shooter, 5.f, 55.f, true });
        }
        for (int i = 0; i < 4; i++)
        {
            auto sp = RandCorridor();
            w3.push_back({ sp.x, sp.y, TDSEnemyType::Patrol, 4.f, 90.f, false });
        }
        for (int i = 0; i < 2; i++)
        {
            auto sp = RandCorridor();
            w3.push_back({ sp.x, sp.y, TDSEnemyType::Tank, 14.f, 38.f, false });
        }
        for (int i = 0; i < 2; i++)
        {
            auto sp = RandHouse();
            w3.push_back({ sp.x, sp.y, TDSEnemyType::Tank, 12.f, 32.f, true });
        }
        waves.push_back(w3);
    }


    void TDSWaveManager::Start()
    {
        BuildWaves();
        TDSGameState::Get().wave = 1;

        auto* assets = Engine::GetInstance()->GetModuleManager()->GetModule<AssetsModule>();

        // Charge toutes les textures nécessaires
        texStand = assets->LoadAsset<Texture>("manRed_stand.png");
        texHold = assets->LoadAsset<Texture>("manRed_hold.png");
        texSoldier = assets->LoadAsset<Texture>("soldier1_stand.png");
        texSoldierGun = assets->LoadAsset<Texture>("soldier1_gun.png");
        texBossStand = assets->LoadAsset<Texture>("robot1_stand.png");
        texBossMachine = assets->LoadAsset<Texture>("hitman1_machine.png");

        Scene* scene = GetOwner()->GetScene();
        for (const auto& go : scene->GetGameObjects())
        {
            mapRef = go->GetComponent<TDSMap>();
            if (mapRef) break;
        }
    }

    // ─── AllEnemiesAndBossDead ───────────────────────────────────────────────

    bool TDSWaveManager::AllEnemiesAndBossDead() const
    {
        Scene* scene = GetOwner()->GetScene();
        for (const auto& go : scene->GetGameObjects())
        {
            if (go->IsMarkedForDeletion()) continue;
            auto* e = go->GetComponent<TDSEnemy>();
            if (e && !e->IsDead()) return false;
            auto* b = go->GetComponent<TDSBoss>();
            if (b && !b->IsDead()) return false;
        }
        return true;
    }

    // ─── Update ─────────────────────────────────────────────────────────────

    void TDSWaveManager::Update(float dt)
    {
        if (done || TDSGameState::Get().gameOver) return;

        // Attente entre vagues
        if (waitingNext)
        {
            if (!AllEnemiesAndBossDead()) return;
            waveTimer += dt;
            if (waveTimer < waveDelay) return;
            waveTimer = 0.f;
            waitingNext = false;
            bossSpawned = false;
            currentWave++;
            spawnIdx = 0;
            spawnTimer = 0.f;
            TDSGameState::Get().wave = currentWave + 1;
        }

        // Toutes les vagues terminées
        if (currentWave >= static_cast<int>(waves.size()))
        {
            if (AllEnemiesAndBossDead())
            {
                done = true;
                TDSGameState::Get().victory = true;
            }
            return;
        }

        const auto& wave = waves[currentWave];

        // Spawn des ennemis normaux
        if (spawnIdx < static_cast<int>(wave.size()))
        {
            spawnTimer += dt;
            if (spawnTimer >= spawnInterval)
            {
                spawnTimer = 0.f;
                pendingSpawn = spawnIdx++;
            }
        }
        else
        {
            // Tous les ennemis normaux spawnés
            // Vague 3 (index 2) → spawn le boss après que la moitié est morte
            if (currentWave == 2 && !bossSpawned)
            {
                // Compte les ennemis encore vivants
                int alive = 0;
                Scene* scene = GetOwner()->GetScene();
                for (const auto& go : scene->GetGameObjects())
                {
                    if (go->IsMarkedForDeletion()) continue;
                    auto* e = go->GetComponent<TDSEnemy>();
                    if (e && !e->IsDead()) alive++;
                }
                // Spawn le boss quand il reste moins de 10 ennemis
                if (alive <= 10)
                {
                    bossSpawned = true;
                    pendingBoss = true;
                }
            }

            // Fin de vague
            if (!waitingNext)
            {
                if (currentWave < static_cast<int>(waves.size()) - 1)
                    waitingNext = true;
                else if (AllEnemiesAndBossDead())
                {
                    done = true;
                    TDSGameState::Get().victory = true;
                }
            }
        }
    }


    void TDSWaveManager::Present()
    {
        // Spawn boss
        if (pendingBoss)
        {
            pendingBoss = false;
            Scene* scene = GetOwner()->GetScene();
            auto* map = mapRef;
            class Texture* etex = enemyTex;

            TowerDefence::SpawnQueue::Get().Push([scene, map,
                tb = texBossStand, tbm = texBossMachine]()
                {
                    auto* obj = scene->CreateGameObject("Boss");
                    obj->SetPosition(Maths::Vector2f(960.f, 960.f));
                    auto* boss = obj->CreateComponent<TDSBoss>();
                    boss->mapRef = map;
                    boss->texture = tb;  
                    boss->textureMachine = tbm;  
                });

            return;
        }

        // Spawn ennemi normal
        if (pendingSpawn < 0) return;
        int idx = pendingSpawn;
        pendingSpawn = -1;

        if (currentWave >= static_cast<int>(waves.size())) return;
        const auto& wave = waves[currentWave];
        if (idx >= static_cast<int>(wave.size())) return;

        const EnemySpawn& sp = wave[idx];
        Scene* scene = GetOwner()->GetScene();
        auto* map = mapRef;
        class Texture* etex = enemyTex;

        static int eid = 0;

        TowerDefence::SpawnQueue::Get().Push([scene, sp, map, ts = texStand, th = texHold, tsol = texSoldier, tsolg = texSoldierGun,
            eid_val = eid++]() {

                auto* obj = scene->CreateGameObject("Enemy_" + std::to_string(eid_val));
                obj->SetPosition(Maths::Vector2f(sp.x, sp.y));
                auto* e = obj->CreateComponent<TDSEnemy>();
                e->type = sp.type;
                e->hp = sp.hp;
                e->maxHp = sp.hp;
                e->speed = sp.speed;
                e->mapRef = map;
                e->spawnedInHouse = sp.inHouse;

                // Assign textures selon le type
                if (sp.type == TDSEnemyType::Chaser || sp.type == TDSEnemyType::Tank)
                {
                    e->texture = ts;    // manRed_stand   → Idle/Patrol
                    e->textureHold = th;    // manRed_hold    → Chase/Attack
                    e->radius = (sp.type == TDSEnemyType::Tank) ? 28.f : 20.f;
                }
                else  // Shooter / Patrol
                {
                    e->texture = tsol;   // soldier1_stand → Idle
                    e->textureHold = tsolg;  // soldier1_gun   → Chase/Attack
                    e->radius = 20.f;
                }

                e->score = (sp.type == TDSEnemyType::Tank) ? 300 :
                    (sp.type == TDSEnemyType::Shooter) ? 150 :
                    (sp.type == TDSEnemyType::Patrol) ? 120 : 100;

                switch (sp.type) {
                case TDSEnemyType::Chaser:
                    e->detectionRange = 300.f; e->attackRange = 35.f; break;
                case TDSEnemyType::Patrol:
                    e->detectionRange = 250.f; e->attackRange = 190.f; break;
                default:
                    e->detectionRange = 340.f; e->attackRange = 210.f; break;
                }
            });
    }
}