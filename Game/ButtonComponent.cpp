#include "ButtonComponent.h"
#include "Engine.h"
#include "Modules/SceneModule.h"
#include "Modules/WindowModule.h"
#include "ModuleManager.h"
#include "Modules/InputModule.h"

// Scènes
#include "TowerDefenseScene.h"
#include "BulletHellSceneS.h"
#include "Match3Scene.h"
#include "BulletHell2Scene.h"

void ButtonComponent::Update(float dt)
{
    Maths::Vector2i mousePosI = InputModule::GetMousePosition();
    sf::Vector2f mousePosF(static_cast<float>(mousePosI.x), static_cast<float>(mousePosI.y));

    sf::Vector2f pos = static_cast<sf::Vector2f>(GetOwner()->GetPosition());
    sf::Vector2f size = static_cast<sf::Vector2f>(GetOwner()->GetScale());

    sf::FloatRect bounds(pos, size);

    if (InputModule::GetMouseButtonDown(sf::Mouse::Button::Left))
    {
        if (bounds.contains(mousePosF))
        {
            OnClick();
        }
    }
}

void ButtonComponent::OnClick()
{
    auto* mm = Engine::GetInstance()->GetModuleManager();
    auto* sceneModule = mm->GetModule<SceneModule>();
    auto* windowModule = mm->GetModule<WindowModule>();

    if (!sceneModule || !windowModule) return;

    if (target == ButtonTarget::BulletHell2)
    {
        windowModule->SetSize(Maths::Vector2u(800, 800));

        if (sf::RenderWindow* sfWin = windowModule->GetWindow())
        {
            sfWin->setView(sf::View(sf::FloatRect({ 0.f, 0.f }, { 800.f, 800.f })));
        }

        sceneModule->SetScene<BulletHell2::BulletHell2Scene>();
    }
    else
    {
        windowModule->SetSize(Maths::Vector2u(1000, 650));

        if (sf::RenderWindow* sfWin = windowModule->GetWindow())
        {
            sfWin->setView(sf::View(sf::FloatRect({ 0.f, 0.f }, { 1000.f, 650.f })));
        }

        if (target == ButtonTarget::BulletHell)
            sceneModule->SetScene<BulletHell::BulletHellSceneS>();
        else if (target == ButtonTarget::Match3)
            sceneModule->SetScene<Match3::Match3Scene>();
        else
            sceneModule->SetScene<TowerDefence::TowerDefenseScene>();
    }
}