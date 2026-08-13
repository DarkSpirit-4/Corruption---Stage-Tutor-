#include "CorruptionUI.h"
#include "CorruptionGauge.h"

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/Font.hpp>

namespace
{
    sf::Font& GetFont()
    {
        static sf::Font font;
        static bool loaded = false;

        if (!loaded)
        {
            font.openFromFile("Assets/ArialMT.ttf");
            loaded = true;
        }

        return font;
    }
}

void CorruptionUI::Render(sf::RenderWindow* _window)
{
    Component::Render(_window);

    if (!gaugeRef || !_window)
        return;

    if (gaugeRef->IsDepleted())
        return; // barre invisible tant que le joueur n'est pas dans une zone

    const sf::Vector2u window_size = _window->getSize();
    const float x = static_cast<float>(window_size.x) - marginRight - barWidth;
    const float y = marginTop;

    sf::RectangleShape background(sf::Vector2f(barWidth, barHeight));
    background.setPosition({ x, y });
    background.setFillColor(sf::Color(60, 60, 60));
    background.setOutlineThickness(2.f);
    background.setOutlineColor(sf::Color::White);
    _window->draw(background);

    const float ratio = gaugeRef->GetValue() / 100.f;
    const float fill_width = barWidth * ratio;

    sf::RectangleShape fill(sf::Vector2f(fill_width, barHeight));
    fill.setPosition({ x, y });
    fill.setFillColor(sf::Color(160, 0, 200));
    _window->draw(fill);

    // Pourcentage affiché au centre exact de la barre
    const int percent = static_cast<int>(gaugeRef->GetValue() + 0.5f); // arrondi au plus proche

    sf::Text label(GetFont(), std::to_string(percent) + "%", 18);
    label.setFillColor(sf::Color::White);

    const sf::FloatRect bounds = label.getLocalBounds();
    label.setOrigin({ bounds.position.x + bounds.size.x * 0.5f, bounds.position.y + bounds.size.y * 0.5f });
    label.setPosition({ x + barWidth * 0.5f, y + barHeight * 0.5f });

    _window->draw(label);
}