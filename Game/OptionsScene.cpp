#include "OptionsScene.h"

#include "Core/GameObject.h"
#include "Components/RectangleShapeRenderer.h"
#include "Components/TextLabel.h"
#include "ButtonComponent.h"
#include "ToggleButtonComponent.h"

namespace
{
    GameObject* CreateToggle(Scene* _scene, const std::string& _name, const Maths::Vector2f& _position, const EToggleType _type)
    {
        constexpr float width = 240.f;
        constexpr float height = 60.f;

        GameObject* toggle = _scene->CreateGameObject(_name);
        toggle->SetPosition(_position);
        toggle->SetScale(Maths::Vector2f(width, height));

        toggle->CreateComponent<RectangleShapeRenderer>();

        auto* label = toggle->CreateComponent<TextLabel>();
        label->characterSize = 24;
        label->offset = Maths::Vector2f(width * 0.5f, height * 0.5f);

        auto* toggle_component = toggle->CreateComponent<ToggleButtonComponent>();
        toggle_component->toggleType = _type;

        return toggle;
    }
}

OptionsScene::OptionsScene() : Scene("OptionsScene")
{
    CreateToggle(this, "SoundToggle", Maths::Vector2f(380.f, 220.f), EToggleType::Sound);
    CreateToggle(this, "VibrationsToggle", Maths::Vector2f(380.f, 300.f), EToggleType::Vibrations);

    constexpr float back_width = 220.f;
    constexpr float back_height = 60.f;

    GameObject* back_button = CreateGameObject("BackButton");
    back_button->SetPosition(Maths::Vector2f(390.f, 400.f));
    back_button->SetScale(Maths::Vector2f(back_width, back_height));

    auto* rect = back_button->CreateComponent<RectangleShapeRenderer>();
    rect->SetColor(sf::Color(100, 100, 100));

    auto* label = back_button->CreateComponent<TextLabel>();
    label->text = "Retour";
    label->characterSize = 26;
    label->offset = Maths::Vector2f(back_width * 0.5f, back_height * 0.5f);

    auto* btn = back_button->CreateComponent<ButtonComponent>();
    btn->target = ButtonTarget::BackToMenu;
}