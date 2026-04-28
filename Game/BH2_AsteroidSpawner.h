#pragma once
#include "Core/Component.h"

namespace BulletHell2 {

    class BH2_AsteroidSpawner : public Component
    {
    public:
        float spawnRate = 0.15f;
        bool canSpawnLaser = false;
        float timer = 0.f;
        bool isEnabled = true;

        void Update(float dt) override;

    private:
        float laserTimer = 0.0f;
    };

} // namespace BulletHell2
