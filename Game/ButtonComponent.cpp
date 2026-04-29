#include "ButtonComponent.h"
#include "Engine.h"
#include "Modules/SceneModule.h"
#include "Modules/WindowModule.h"
#include "ModuleManager.h"
#include "Modules/InputModule.h"
#include "Core/GameObject.h"

// Scènes
#include "TowerDefenseScene.h"
#include "TowerDefense2Scene.h" // Ta nouvelle scène
#include "BulletHellSceneS.h"
#include "Match3Scene.h"
#include "BulletHell2Scene.h"

// Respect de la signature du moteur : const float _delta_time
void ButtonComponent::Update(const float _delta_time)
{
    // Récupération de la position via le module Input
    Maths::Vector2i mousePosI = InputModule::GetMousePosition();
    sf::Vector2f mousePosF(static_cast<float>(mousePosI.x), static_cast<float>(mousePosI.y));

    // Récupération des données de l'Owner
    sf::Vector2f pos(GetOwner()->GetPosition().x, GetOwner()->GetPosition().y);
    sf::Vector2f size(GetOwner()->GetScale().x, GetOwner()->GetScale().y);

    sf::FloatRect bounds(pos, size);

    // Utilisation de la signature exacte sf::Mouse::Button::Left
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
    // CAS 2 : Bullet Hell 2 (800x800)
    else if (target == ButtonTarget::BulletHell2)
    {
        windowModule->SetSize(Maths::Vector2u(800, 800));

        if (sf::RenderWindow* sfWin = windowModule->GetWindow())
        {
            sfWin->setView(sf::View(sf::FloatRect({ 0.f, 0.f }, { 800.f, 800.f })));
        }

        sceneModule->SetScene<BulletHell2::BulletHell2Scene>();
    }
    // CAS 3 : Autres scènes (Taille par défaut)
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
        else // TowerDefense classique
            sceneModule->SetScene<TowerDefence::TowerDefenseScene>();
    }
}