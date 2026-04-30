#include "MenuScene.h"
#include "ButtonComponent.h"
#include "RectangleShapeRenderer.h"

MenuScene::MenuScene() : Scene("MenuScene")
{
    CreateButton("Play TD", Maths::Vector2f(200, 100), ButtonTarget::TowerDefense);
    CreateButton("Play Bullet Hell", Maths::Vector2f(200, 200), ButtonTarget::BulletHell);
    CreateButton("Play Match 3", Maths::Vector2f(400, 400), ButtonTarget::Match3);
    CreateButton("Play Bullet Hell 2", Maths::Vector2f(600, 100), ButtonTarget::BulletHell2);
    CreateButton("Play TD 2", Maths::Vector2f(600, 200), ButtonTarget::TowerDefense2);
    CreateButton("Play Clicker 2", Maths::Vector2f(600, 300), ButtonTarget::Clicker2);
    CreateButton("Play Clicker", Maths::Vector2f(200, 300), ButtonTarget::Clicker);
    CreateButton("Top Down Shooter", { 200, 400 }, ButtonTarget::TopDown);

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
    else if (target == ButtonTarget::Clicker)
        rect->SetColor(sf::Color(100, 200, 200));

    auto* btn = button->CreateComponent<ButtonComponent>();
    btn->target = target;
}
