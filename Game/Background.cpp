#include "Background.h"

#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/RenderWindow.hpp>

#include "Assets/Texture.h"
#include "Modules/WindowModule.h"
#include "Engine.h"
#include "ModuleManager.h"

void Background::Start() 
{
    Component::Start();

    if (texture)
    {
        const_cast<sf::Texture&>(texture->GetTexture()).setRepeated(true);

        const float texture_height = static_cast<float>(texture->GetTexture().getSize().y);
        offsetY = texture_height; // démarre depuis le bas de l'image
    }
}

void Background::Update(const float _delta_time) // Fond d'écran animé qui défile verticalement en boucle et est mis à l'échelle sur la fenêtre
{
    if (!texture)
        return;

    offsetY -= scrollSpeed * _delta_time;

    const float texture_height = static_cast<float>(texture->GetTexture().getSize().y);
    if (texture_height > 0.f)
    {
        while (offsetY < 0.f)
            offsetY += texture_height;

        while (offsetY >= texture_height)
            offsetY -= texture_height;
    }
}

void Background::Render(sf::RenderWindow* _window)
{
    Component::Render(_window);

    if (!texture || !_window)
        return;

    const WindowModule* window_module = Engine::GetInstance()->GetModuleManager()->GetModule<WindowModule>();
    const Maths::Vector2u window_size = window_module->GetSize();

    const sf::Vector2u texture_size = texture->GetTexture().getSize();
    if (texture_size.x == 0 || texture_size.y == 0)
        return;

    constexpr float overscan = 1.1f;

    const float target_width = static_cast<float>(window_size.x) * overscan;
    const float target_height = static_cast<float>(window_size.y) * overscan;

    const float scale = target_width / static_cast<float>(texture_size.x);
    const float rect_height_in_texture_space = target_height / scale;

    sf::Sprite sprite(texture->GetTexture());

    const sf::IntRect rect(
        sf::Vector2i(0, static_cast<int>(offsetY)),
        sf::Vector2i(static_cast<int>(texture_size.x), static_cast<int>(rect_height_in_texture_space) + 1)
    );

    sprite.setTextureRect(rect);
    sprite.setScale({ scale, scale });
    sprite.setPosition({ 0.f, 0.f });
    sprite.setColor(tint);

    _window->draw(sprite);
}