#include "BulletHellSceneS.h"
#include "PlayerS.h"
#include "BHWaveManager.h"
#include "BHCollisionSystem.h"
#include "BHHUD.h"
#include "BHGameState.h"

namespace BulletHell {

    BulletHellSceneS::BulletHellSceneS() : Scene("BulletHell")
    {
        BHGameState::Get().Reset();

        GameObject* playerObj = CreateGameObject("Player");
        playerObj->SetPosition(Maths::Vector2f(500.f, 500.f));  
        playerObj->CreateComponent<PlayerS>();

        GameObject* waveObj = CreateGameObject("WaveManager");
        waveObj->CreateComponent<BHWaveManager>();

        GameObject* collObj = CreateGameObject("CollisionSystem");
        collObj->CreateComponent<BHCollisionSystem>();

        GameObject* hudObj = CreateGameObject("HUD");
        hudObj->CreateComponent<BHHUD>();
    }

}