#include "ButtonComponent.h"

#include <SFML/Graphics/Rect.hpp>
#include <SFML/Window/Mouse.hpp>

#include "Engine.h"
#include "ModuleManager.h"
#include "Modules/SceneModule.h"
#include "Modules/WindowModule.h"
#include "Modules/InputModule.h"
#include "Modules/AudioModule.h"
#include "Core/GameObject.h"

#include "GameScene.h"
#include "MenuScene.h"
#include "OptionsScene.h"

void ButtonComponent::Update(const float _delta_time)
{
    const Maths::Vector2i mouse_pos_i = InputModule::GetMousePosition();
    const sf::Vector2f mouse_pos_f(static_cast<float>(mouse_pos_i.x), static_cast<float>(mouse_pos_i.y));

    const GameObject* owner = GetOwner();
    const sf::Vector2f position(owner->GetPosition().x, owner->GetPosition().y);
    const sf::Vector2f size(owner->GetScale().x, owner->GetScale().y);

    const sf::FloatRect bounds(position, size);

    if (InputModule::GetMouseButtonDown(sf::Mouse::Button::Left))
    {
        if (bounds.contains(mouse_pos_f))
        {
            OnClick();
        }
    }
}

void ButtonComponent::OnClick()
{
    auto* module_manager = Engine::GetInstance()->GetModuleManager();
    auto* scene_module = module_manager->GetModule<SceneModule>();
    auto* window_module = module_manager->GetModule<WindowModule>();

    if (!scene_module || !window_module)
        return;

    switch (target)
    {
    case ButtonTarget::Play:
    {
        window_module->SetSize(Maths::Vector2u(800, 800));

        if (sf::RenderWindow* sf_window = window_module->GetWindow())
        {
            sf_window->setView(sf::View(sf::FloatRect({ 0.f, 0.f }, { 800.f, 800.f })));
        }

        if (AudioModule* audio = module_manager->GetModule<AudioModule>())
        {
            audio->PlayMusic("MainTheme.wav", 50.f, true);
        }

        scene_module->SetScene<GameScene>();
        break;
    }
    case ButtonTarget::Options:
        scene_module->SetScene<OptionsScene>();
        break;
    case ButtonTarget::Quit:
        Engine::GetInstance()->RequestQuit();
        break;
    case ButtonTarget::BackToMenu:
    {
        window_module->SetSize(Maths::Vector2u(1000, 650));

        if (sf::RenderWindow* sf_window = window_module->GetWindow())
        {
            sf_window->setView(sf::View(sf::FloatRect({ 0.f, 0.f }, { 1000.f, 650.f })));
        }

        scene_module->SetScene<MenuScene>();
        break;
    }
    }
}