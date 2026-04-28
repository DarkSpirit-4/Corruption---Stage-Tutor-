#include "BH2_AsteroidSpawner.h"
#include "BH2_Asteroid.h"
#include "BH2_LaserTrap.h"
#include "Core/GameObject.h"
#include "Engine.h"
#include "Modules/SceneModule.h"
#include "Modules/AssetsModule.h"
#include "Core/Scene.h"
#include "Components/SpriteRenderer.h"
#include "Components/RectangleShapeRenderer.h"
#include "Components/SquareCollider.h"
#include "Assets/Texture.h"
#include <cstdlib>

namespace BulletHell2 {

    void BH2_AsteroidSpawner::Update(float dt)
    {
        if (!isEnabled) return;

        timer += dt;
        if (canSpawnLaser) laserTimer += dt;

        auto* sm = Engine::GetInstance()->GetModuleManager()->GetModule<SceneModule>();
        if (!sm) return;
        Scene* scene = sm->GetSceneByName("BulletHell2");
        if (!scene) return;

        // Spawn asteroïdes
        if (timer >= spawnRate)
        {
            timer = 0.f;
            float x = static_cast<float>(rand() % 800);

            GameObject* asteroid = scene->CreateGameObject("Asteroid");
            asteroid->SetPosition(Maths::Vector2f(x, -100.f));
            asteroid->SetScale(Maths::Vector2f(0.15f, 0.15f));
            asteroid->CreateComponent<BH2_Asteroid>();

            auto* assets = Engine::GetInstance()->GetModuleManager()->GetModule<AssetsModule>();
            if (assets)
            {
                Texture* texture = assets->LoadAsset<Texture>("spaceMeteors_003.png");
                if (texture)
                {
                    asteroid->CreateComponent<SpriteRenderer>(texture);
                    sf::Vector2u texSize = texture->GetTexture().getSize();
                    Maths::Vector2f scale = asteroid->GetScale();
                    auto* collider = asteroid->CreateComponent<SquareCollider>();
                    collider->SetWidth(static_cast<float>(texSize.x) * scale.x * 0.8f);
                    collider->SetHeight(static_cast<float>(texSize.y) * scale.y * 0.8f);
                }
            }
        }

        // Spawn laser
        if (canSpawnLaser && laserTimer >= 4.0f)
        {
            laserTimer = 0.f;
            GameObject* laser = scene->CreateGameObject("LaserTrap");
            if (laser)
            {
                float randomY = 100.f + static_cast<float>(rand() % 500);
                laser->SetPosition(Maths::Vector2f(-100.f, randomY));
                auto* rend = laser->CreateComponent<RectangleShapeRenderer>();
                if (rend) {
                    rend->SetSize(Maths::Vector2f(2000.f, 30.f));
                    rend->SetColor(sf::Color(255, 0, 0, 0));
                }
                laser->CreateComponent<BH2_LaserTrap>();
            }
        }
    }

} // namespace BulletHell2
