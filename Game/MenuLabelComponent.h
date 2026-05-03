#pragma once
#include "Core/Component.h"
#include <SFML/Graphics.hpp>
#include <string>

class MenuLabelComponent : public Component
{
public:
    std::string  line1;          // nom du jeu
    std::string  line2;          // "made by ..."
    sf::Color    color1 = sf::Color::White;
    sf::Color    color2 = sf::Color(200, 200, 200);
    sf::Vector2f size = sf::Vector2f(220.f, 70.f);  // taille du bouton parent

    void Start()  override;
    void Render(sf::RenderWindow* window) override;

private:
    sf::Font* fontPtr = nullptr;
    bool      fontLoaded = false;
};