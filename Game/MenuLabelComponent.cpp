#include "MenuLabelComponent.h"
#include "Core/GameObject.h"

void MenuLabelComponent::Start()
{
    static sf::Font sharedFont;
    static bool loaded = false;
    if (!loaded)
    {
        const char* paths[] = {
            "C:/Windows/Fonts/arial.ttf",
            "C:/Windows/Fonts/segoeui.ttf",
            "C:/Windows/Fonts/tahoma.ttf",
            nullptr
        };
        for (int i = 0; paths[i]; ++i)
            if (sharedFont.openFromFile(paths[i])) { loaded = true; break; }
    }
    if (loaded) { fontPtr = &sharedFont; fontLoaded = true; }
}

void MenuLabelComponent::Render(sf::RenderWindow* window)
{
    if (!fontLoaded) return;
    Maths::Vector2f pos = GetOwner()->GetPosition();

    // Ligne 1 — nom du jeu (centré verticalement dans la moitié haute)
    sf::Text t1(*fontPtr, line1, 18);
    t1.setFillColor(color1);
    sf::FloatRect b1 = t1.getLocalBounds();
    t1.setOrigin({ b1.position.x + b1.size.x / 2.f,
                   b1.position.y + b1.size.y / 2.f });
    t1.setPosition({ pos.x + size.x / 2.f, pos.y + size.y * 0.32f });
    window->draw(t1);

    // Ligne 2 — made by (centré dans la moitié basse, plus petit)
    sf::Text t2(*fontPtr, line2, 13);
    t2.setFillColor(color2);
    sf::FloatRect b2 = t2.getLocalBounds();
    t2.setOrigin({ b2.position.x + b2.size.x / 2.f,
                   b2.position.y + b2.size.y / 2.f });
    t2.setPosition({ pos.x + size.x / 2.f, pos.y + size.y * 0.68f });
    window->draw(t2);
}