#include "Engine.h"
#include "Modules/SceneModule.h"
#include "MenuScene.h"

int main(const int _argc, const char** _argv)
{
    Engine* const engine = Engine::GetInstance();
    engine->Init(_argc, _argv);

    engine->GetModuleManager()
        ->GetModule<SceneModule>()
        ->SetScene<MenuScene>();

    engine->Run();

    return 0;
}