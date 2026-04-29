#include "Modules/WindowModule.h"

#include <iostream>

#include <SFML/Window/Event.hpp>

#include "Engine.h"

void WindowModule::Awake()
{
    Module::Awake();

    window = new sf::RenderWindow(sf::VideoMode({1000, 650}), "SFML Discovery Engine");
}

void WindowModule::PreRender()
{
    Module::PreRender();

    window->clear(sf::Color::Black);
}

void WindowModule::Present()
{
    Module::Present();

    window->display();
}

void WindowModule::Destroy()
{
    Module::Destroy();

    window->close();
}

Maths::Vector2u WindowModule::GetSize() const
{
    return static_cast<Maths::Vector2u>(window->getSize());
}

void WindowModule::SetSize(const Maths::Vector2u _size) const
{
    window->setSize(sf::Vector2u(_size.x, _size.y));
    // ? On synchronise la vue avec la nouvelle taille
    window->setView(sf::View(sf::FloatRect(
        { 0.f, 0.f },
        { static_cast<float>(_size.x), static_cast<float>(_size.y) }
    )));
}

void WindowModule::SetTitle(const std::string& _title) const
{
    window->setTitle(_title);
}
