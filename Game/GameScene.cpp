#include "GameScene.h"

#include <cstdlib>
#include <ctime>

#include "Core/GameObject.h"
#include "Components/SpriteRenderer.h"
#include "Components/SquareCollider.h"
#include "Assets/Texture.h"
#include "Modules/AssetsModule.h"
#include "Engine.h"
#include "ModuleManager.h"
#include "Player.h"
#include "Shooter.h"
#include "Health.h"
#include "HealthUI.h"
#include "CorruptionGauge.h"
#include "CorruptionUI.h"
#include "BulletSpawner.h"
#include "OrbSpawner.h"
#include "EnemySpawner.h"
#include "LaserSpawner.h"
#include "RusherSpawner.h"
#include "ZoneManager.h"
#include "Background.h"
#include "GameState.h"
#include "Boss.h"

GameScene::GameScene() : Scene("GameScene")
{
    Boss::HasBeenDefeated = false; // un reset pour chaque nouvelle partie
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    AssetsModule* assets = Engine::GetInstance()->GetModuleManager()->GetModule<AssetsModule>();

    // Background
    GameObject* background = CreateGameObject("Background");
    if (assets)
    {
        Texture* bg_texture = assets->LoadAsset<Texture>("Background11.png");
        if (bg_texture)
        {
            auto* bg_component = background->CreateComponent<Background>();
            bg_component->texture = bg_texture;
            bg_component->scrollSpeed = 250.f;
            bg_component->tint = sf::Color(255, 160, 122); // petite teinte
        }
    }

    GameObject* player = CreateGameObject("Player");
    player->SetPosition(Maths::Vector2f(400.f, 500.f));
    player->SetScale(Maths::Vector2f(0.6f, 0.6f));

    auto* collider = player->CreateComponent<SquareCollider>();
    collider->SetWidth(40.f);
    collider->SetHeight(40.f);

    if (assets)
    {
        Texture* ship_texture = assets->LoadAsset<Texture>("Player.png");
        if (ship_texture)
            player->CreateComponent<SpriteRenderer>(ship_texture);
    }

    player->CreateComponent<Player>();
    player->CreateComponent<Shooter>();

    auto* health = player->CreateComponent<Health>();
    health->maxHealth = 5;
    health->currentHealth = 5;

    GameObject* game_manager = CreateGameObject("GameManager");

    auto* gauge = game_manager->CreateComponent<CorruptionGauge>();
    gauge->value = 100.f;
    gauge->increasePerSecond = 0.5f;

    game_manager->CreateComponent<BulletSpawner>();
    game_manager->CreateComponent<OrbSpawner>();
    game_manager->CreateComponent<EnemySpawner>();
    game_manager->CreateComponent<LaserSpawner>();
    game_manager->CreateComponent<RusherSpawner>();
    game_manager->CreateComponent<ZoneManager>();

    GameObject* hud = CreateGameObject("HUD");

    auto* health_ui = hud->CreateComponent<HealthUI>();
    health_ui->healthRef = health;

    auto* corruption_ui = hud->CreateComponent<CorruptionUI>();
    corruption_ui->gaugeRef = gauge;

    // Surveille en continu la mort du joueur / du boss pour déclencher GameOverScene ou VictoryScene
    GameObject* watcher = CreateGameObject("GameState");
    watcher->CreateComponent<GameState>();
}