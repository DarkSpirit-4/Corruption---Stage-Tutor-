#pragma once
#include "Core/Component.h"

namespace BulletHell2 {

    enum class BH2_GamePhase
    {
        Asteroids1,
        BulletHell1,
        Asteroids2,
        BulletHell2
    };

    class BH2_GameManager : public Component
    {
    public:
        bool canSpawnLaser = false;
        void Update(float dt) override;

    private:
        float timer = 0.f;
        BH2_GamePhase currentPhase = BH2_GamePhase::Asteroids1;
        void SwitchPhase(BH2_GamePhase newPhase);
    };

} // namespace BulletHell2
