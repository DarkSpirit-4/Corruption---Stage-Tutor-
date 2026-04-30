#include "ButtonComponent.h"
#include "Engine.h"
#include "Modules/SceneModule.h"
#include "Modules/WindowModule.h"
#include "ModuleManager.h"
#include "Modules/InputModule.h"
#include "Core/GameObject.h"

// Scènes
#include "TowerDefenseScene.h"
#include "TowerDefense2Scene.h"
#include "BulletHellSceneS.h"
#include "Match3Scene.h"
#include "BulletHell2Scene.h"
#include "Clicker2Scene.h"
#include "ClickerScene.h"
#include "TopDownScene.h"

void ButtonComponent::Update(const float _delta_time)
{
    Maths::Vector2i mousePosI = InputModule::GetMousePosition();
    sf::Vector2f mousePosF(static_cast<float>(mousePosI.x), static_cast<float>(mousePosI.y));

    sf::Vector2f pos(GetOwner()->GetPosition().x, GetOwner()->GetPosition().y);
    sf::Vector2f size(GetOwner()->GetScale().x, GetOwner()->GetScale().y);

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

    if (target == ButtonTarget::TowerDefense2)
    {
        windowModule->SetSize(Maths::Vector2u(900, 800));

        if (sf::RenderWindow* sfWin = windowModule->GetWindow())
        {
            sfWin->setView(sf::View(sf::FloatRect({ 0.f, 0.f }, { 900.f, 800.f })));
        }

        sceneModule->SetScene<TowerDefense2::TowerDefense2Scene>();
    }
    else if (target == ButtonTarget::BulletHell2)
    {
        windowModule->SetSize(Maths::Vector2u(800, 800));

        if (sf::RenderWindow* sfWin = windowModule->GetWindow())
        {
            sfWin->setView(sf::View(sf::FloatRect({ 0.f, 0.f }, { 800.f, 800.f })));
        }

        sceneModule->SetScene<BulletHell2::BulletHell2Scene>();
    }

    else if (target == ButtonTarget::Clicker2)
    {
        windowModule->SetSize(Maths::Vector2u(700, 700));
        if (sf::RenderWindow* sfWin = windowModule->GetWindow())
        {
            sfWin->setView(sf::View(sf::FloatRect({ 0.f, 0.f }, { 700.f, 700.f })));
        }
        sceneModule->SetScene<Clicker2::Clicker2Scene>();
    }

    else if (target == ButtonTarget::Clicker)
    {
        windowModule->SetSize(Maths::Vector2u(1000, 700));
        if (sf::RenderWindow* sfWin = windowModule->GetWindow())
        {
            sfWin->setView(sf::View(sf::FloatRect({ 0.f, 0.f }, { 1000.f, 700.f })));
        }
        sceneModule->SetScene<Clicker::ClickerScene>();
    }

    else if (target == ButtonTarget::TopDown)
    {
        windowModule->SetSize(Maths::Vector2u(1000, 700));
        if (sf::RenderWindow* sfWin = windowModule->GetWindow())
        {
            sfWin->setView(sf::View(sf::FloatRect({ 0.f, 0.f }, { 1000.f, 700.f })));
        }
        sceneModule->SetScene<TopDown::TopDownScene>();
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