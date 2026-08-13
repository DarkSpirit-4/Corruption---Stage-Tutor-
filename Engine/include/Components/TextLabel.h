#pragma once
#include "Core/Component.h"
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Text.hpp>
#include <string>
#include "Maths/Vector2.h"

class TextLabel final : public Component
{
public:
    void Render(sf::RenderWindow* _window) override;

    std::string text;
    unsigned int characterSize = 24;
    sf::Color color = sf::Color::White;
    Maths::Vector2f offset = Maths::Vector2f(0.f, 0.f); // décalage par rapport à la position du GameObject

private:
    static sf::Font& GetFont();
};