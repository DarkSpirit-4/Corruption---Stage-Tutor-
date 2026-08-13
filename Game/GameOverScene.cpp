#include "GameOverScene.h"

#include "Core/GameObject.h"
#include "Components/RectangleShapeRenderer.h"
#include "Components/TextLabel.h"
#include "ButtonComponent.h"
#include "Modules/WindowModule.h"
#include "Modules/AudioModule.h"
#include "Engine.h"
#include "ModuleManager.h"

GameOverScene::GameOverScene() : Scene("GameOverScene")
{
    const WindowModule* window_module = Engine::GetInstance()->GetModuleManager()->GetModule<WindowModule>();
    const Maths::Vector2u window_size = window_module->GetSize();
    const float screen_width = static_cast<float>(window_size.x);
    const float screen_height = static_cast<float>(window_size.y);

    // Fond noir plein écran
    GameObject* background = CreateGameObject("Background");
    background->SetPosition(Maths::Vector2f(screen_width * 0.5f, screen_height * 0.5f));
    background->SetScale(Maths::Vector2f(1.f, 1.f));

    auto* bg_rect = background->CreateComponent<RectangleShapeRenderer>();
    bg_rect->SetColor(sf::Color::Black);
    bg_rect->SetSize(Maths::Vector2f(screen_width * 2.f, screen_height * 2.f));

    // Titre "Game Over"
    GameObject* title = CreateGameObject("Title");
    title->SetPosition(Maths::Vector2f(screen_width * 0.5f, screen_height * 0.28f));

    auto* title_label = title->CreateComponent<TextLabel>();
    title_label->text = "Game Over";
    title_label->characterSize = 48;
    title_label->color = sf::Color(220, 40, 40);

    // Bouton Rejouer
    GameObject* retry_button = CreateGameObject("RetryButton");
    retry_button->SetPosition(Maths::Vector2f(screen_width * 0.5f - 110.f, screen_height * 0.42f));
    retry_button->SetScale(Maths::Vector2f(220.f, 60.f));

    auto* retry_rect = retry_button->CreateComponent<RectangleShapeRenderer>();
    retry_rect->SetColor(sf::Color(140, 0, 180));

    auto* retry_label = retry_button->CreateComponent<TextLabel>();
    retry_label->text = "Rejouer";
    retry_label->characterSize = 26;
    retry_label->offset = Maths::Vector2f(110.f, 30.f);

    auto* retry_btn = retry_button->CreateComponent<ButtonComponent>();
    retry_btn->target = ButtonTarget::Play;

    // Bouton Menu
    GameObject* menu_button = CreateGameObject("MenuButton");
    menu_button->SetPosition(Maths::Vector2f(screen_width * 0.5f - 110.f, screen_height * 0.52f));
    menu_button->SetScale(Maths::Vector2f(220.f, 60.f));

    auto* menu_rect = menu_button->CreateComponent<RectangleShapeRenderer>();
    menu_rect->SetColor(sf::Color(100, 100, 100));

    auto* menu_label = menu_button->CreateComponent<TextLabel>();
    menu_label->text = "Menu";
    menu_label->characterSize = 26;
    menu_label->offset = Maths::Vector2f(110.f, 30.f);

    auto* menu_btn = menu_button->CreateComponent<ButtonComponent>();
    menu_btn->target = ButtonTarget::BackToMenu;

    if (AudioModule* audio = Engine::GetInstance()->GetModuleManager()->GetModule<AudioModule>())
    {
        audio->PlaySound("GameOver.wav", 80.f);
    }
}