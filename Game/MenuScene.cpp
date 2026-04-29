#include "MenuScene.h"
#include "ButtonComponent.h"
#include "RectangleShapeRenderer.h"

MenuScene::MenuScene() : Scene("MenuScene")
{
    CreateButton("Play TD", Maths::Vector2f(200, 150), ButtonTarget::TowerDefense);
    CreateButton("Play Bullet Hell", Maths::Vector2f(200, 250), ButtonTarget::BulletHell);
    CreateButton("Play Match 3", Maths::Vector2f(200, 350), ButtonTarget::Match3);
    CreateButton("Play Bullet Hell 2", Maths::Vector2f(600, 150), ButtonTarget::BulletHell2);
    CreateButton("Play TD 2", Maths::Vector2f(600, 250), ButtonTarget::TowerDefense2);
    CreateButton("Play Clicker 2", Maths::Vector2f(600, 350), ButtonTarget::Clicker2);
}

void MenuScene::CreateButton(const std::string& name,
    const Maths::Vector2f& pos,
    ButtonTarget target)
{
    GameObject* button = CreateGameObject(name);
    button->SetPosition(pos);
    button->SetScale(Maths::Vector2f(220, 70));

    auto* rect = button->CreateComponent<RectangleShapeRenderer>();
    if (target == ButtonTarget::TowerDefense)
        rect->SetColor(sf::Color::Blue);
    else if (target == ButtonTarget::BulletHell)
        rect->SetColor(sf::Color(140, 0, 180));
    else if (target == ButtonTarget::Match3)
        rect->SetColor(sf::Color(0, 160, 80));
    else if (target == ButtonTarget::BulletHell2)
        rect->SetColor(sf::Color(200, 80, 0));
    else if (target == ButtonTarget::TowerDefense2)
        rect->SetColor(sf::Color(0, 100, 200));
    else if (target == ButtonTarget::Clicker2)
        rect->SetColor(sf::Color(200, 200, 0));

    auto* btn = button->CreateComponent<ButtonComponent>();
    btn->target = target;
}
