#include "MenuScene.h"

#include "Core/GameObject.h"
#include "Components/RectangleShapeRenderer.h"
#include "Components/TextLabel.h"
#include "ButtonComponent.h"
#include "Background.h"
#include "Assets/Texture.h"
#include "Modules/AssetsModule.h"
#include "Modules/AudioModule.h"
#include "Engine.h"
#include "ModuleManager.h"

namespace
{
    GameObject* CreateMenuButton(Scene* _scene, const std::string& _name, const Maths::Vector2f& _position,
        const std::string& _label, const sf::Color& _color, const ButtonTarget _target)
    {
        constexpr float width = 220.f;
        constexpr float height = 60.f;

        GameObject* button = _scene->CreateGameObject(_name);
        button->SetPosition(_position);
        button->SetScale(Maths::Vector2f(width, height));

        auto* rect = button->CreateComponent<RectangleShapeRenderer>();
        rect->SetColor(_color);

        auto* label = button->CreateComponent<TextLabel>();
        label->text = _label;
        label->characterSize = 26;
        label->offset = Maths::Vector2f(width * 0.5f, height * 0.5f);

        auto* btn = button->CreateComponent<ButtonComponent>();
        btn->target = _target;

        return button;
    }
}

MenuScene::MenuScene() : Scene("MenuScene")
{
    // Background
    GameObject* background = CreateGameObject("Background");

    if (AssetsModule* assets = Engine::GetInstance()->GetModuleManager()->GetModule<AssetsModule>())
    {
        if (Texture* bg_texture = assets->LoadAsset<Texture>("BackgroundMenu.jpg"))
        {
            auto* bg_component = background->CreateComponent<Background>();
            bg_component->texture = bg_texture;
            bg_component->scrollSpeed = 0.f;
            bg_component->tint = sf::Color(255, 163, 195); // petite teinte
        }
    }

    CreateMenuButton(this, "PlayButton", Maths::Vector2f(390.f, 220.f), "Jouer", sf::Color(140, 0, 180), ButtonTarget::Play);
    CreateMenuButton(this, "OptionsButton", Maths::Vector2f(390.f, 300.f), "Options", sf::Color(80, 80, 200), ButtonTarget::Options);
    CreateMenuButton(this, "QuitButton", Maths::Vector2f(390.f, 380.f), "Quitter", sf::Color(150, 30, 30), ButtonTarget::Quit);

    if (AudioModule* audio = Engine::GetInstance()->GetModuleManager()->GetModule<AudioModule>())
    {
        audio->PlayMusic("MenuTheme.wav", 50.f, true);
    }
}