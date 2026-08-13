#include "Components/TextLabel.h"

#include <SFML/Graphics/RenderWindow.hpp>

#include "Core/GameObject.h"
#include "Utils/Logger/Logger.h"

sf::Font& TextLabel::GetFont()
{
    static sf::Font font;
    static bool loaded = false;

    if (!loaded)
    {
        if (!font.openFromFile("Assets/ArialMT.ttf"))
        {
            Logger::Log(ELogLevel::Error, "Failed to load font: Assets/ArialMT.ttf");
        }
        loaded = true;
    }

    return font;
}

void TextLabel::Render(sf::RenderWindow* _window)
{
    Component::Render(_window);

    if (!_window)
        return;

    const GameObject* owner = GetOwner();
    if (!owner)
        return;

    sf::Text sf_text(GetFont(), text, characterSize);
    sf_text.setFillColor(color);

    const sf::FloatRect bounds = sf_text.getLocalBounds();
    sf_text.setOrigin({ bounds.position.x + bounds.size.x * 0.5f, bounds.position.y + bounds.size.y * 0.5f });

    const Maths::Vector2f position = owner->GetPosition() + offset;
    sf_text.setPosition({ position.x, position.y });

    _window->draw(sf_text);
}