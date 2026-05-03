#include "MenuScene.h"
#include "ButtonComponent.h"
#include "RectangleShapeRenderer.h"
#include "MenuLabelComponent.h"

MenuScene::MenuScene() : Scene("MenuScene")
{
    
    CreateButton("Tower Defense", Maths::Vector2f(200, 100),
        ButtonTarget::TowerDefense,
        "Tower Defense", "made by K2-ice", sf::Color::Blue);

    CreateButton("Bullet Hell", Maths::Vector2f(200, 200),
        ButtonTarget::BulletHell,
        "Bullet Hell", "made by K2-ice", sf::Color(140, 0, 180));

    CreateButton("Clicker", Maths::Vector2f(200, 300),
        ButtonTarget::Clicker,
        "Clicker", "made by K2-ice", sf::Color(100, 200, 200));

   
    CreateButton("Bullet Hell 2", Maths::Vector2f(600, 100),
        ButtonTarget::BulletHell2,
        "Bullet Hell 2", "made by DarkSpirit", sf::Color(200, 80, 0));

    CreateButton("Tower Defense 2", Maths::Vector2f(600, 200),
        ButtonTarget::TowerDefense2,
        "Tower Defense 2", "made by DarkSpirit", sf::Color(0, 100, 200));

    CreateButton("Clicker 2", Maths::Vector2f(600, 300),
        ButtonTarget::Clicker2,
        "Clicker 2", "made by DarkSpirit", sf::Color(200, 200, 0));

    CreateButton("Match 3", Maths::Vector2f(350, 430),
        ButtonTarget::Match3,
        "Match 3", "made by K2-ice & DarkSpirit", sf::Color(0, 160, 80));

    CreateButton("Top Down", Maths::Vector2f(350, 530),
        ButtonTarget::TopDown,
        "Top Down Shooter", "made by K2-ice & DarkSpirit", sf::Color(160, 60, 60));
}

void MenuScene::CreateButton(const std::string& name,
    const Maths::Vector2f& pos,
    ButtonTarget target,
    const std::string& label1,
    const std::string& label2,
    sf::Color color)
{
    GameObject* button = CreateGameObject(name);
    button->SetPosition(pos);
    button->SetScale(Maths::Vector2f(220, 70));

    auto* rect = button->CreateComponent<RectangleShapeRenderer>();
    rect->SetColor(color);

    auto* lbl = button->CreateComponent<MenuLabelComponent>();
    lbl->line1 = label1;
    lbl->line2 = label2;
    lbl->size = sf::Vector2f(220.f, 70.f);

    auto* btn = button->CreateComponent<ButtonComponent>();
    btn->target = target;
}