#include "Components/RectangleShapeRenderer.h"

#include <iostream>

#include <imgui-SFML.h>

#include "SFML/Graphics/Shape.hpp"
#include "Utils/ImGuiUtilities.h"

RectangleShapeRenderer::RectangleShapeRenderer()
{
    shape = new sf::RectangleShape();
}

RectangleShapeRenderer::~RectangleShapeRenderer()
{
    delete shape;
    shape = nullptr;
}

void RectangleShapeRenderer::Render(sf::RenderWindow* _window)
{
    ARenderedComponent::Render(_window);

    const GameObject* owner = GetOwner();

    sf::RectangleShape shapeR;
    shapeR.setSize(sf::Vector2f(GetOwner()->GetScale()));
    shapeR.setPosition(sf::Vector2f(GetOwner()->GetPosition()));
    shapeR.setFillColor(color);

    const Maths::Vector2<float> position = owner->GetPosition();
    shape->setPosition({position.x, position.y});
    shape->setSize(static_cast<sf::Vector2f>(owner->GetScale() * size));
    shape->setRotation(owner->GetRotation());
    shape->setFillColor(color);

    _window->draw(*shape);
    _window->draw(shapeR);
}

void RectangleShapeRenderer::OnDebug()
{
    ARenderedComponent::OnDebug();

    const auto min = static_cast<Maths::Vector2f>(shape->getPosition());
    const auto size = static_cast<Maths::Vector2f>(shape->getSize());
    const Maths::Vector2f max = min + size;

    ImGui::GetBackgroundDrawList()->AddRect(static_cast<ImVec2>(min), static_cast<ImVec2>(max), ImU32(0));

    /*	
    ImGui::Begin("RectangleShapeRenderer");
    if (ImGui::Button("Click"))
        std::cout << "COUCOU";
    ImGui::End();

    */
}
