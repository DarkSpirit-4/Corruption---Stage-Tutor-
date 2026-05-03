#pragma once
#include "Core/Scene.h"
#include "Components/RectangleShapeRenderer.h"
#include "ButtonComponent.h"
#include <SFML/Graphics.hpp>
#include <string>

class MenuScene : public Scene {

public:

    MenuScene();
private:

    void CreateButton(const std::string& name,
        const Maths::Vector2f& pos,
        ButtonTarget target,
        const std::string& label1,
        const std::string& label2,
        sf::Color color);
};