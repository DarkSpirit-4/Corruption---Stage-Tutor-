#include "ClickerComponent.h"
#include "ClickerGameState.h"
#include "Core/GameObject.h"
#include "InputModule.h"
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <SFML/Graphics.hpp>

namespace Clicker {

    void ClickerComponent::Start()
    {
        ClickerGameState::Get().Reset();
        std::srand(static_cast<unsigned>(std::time(nullptr)));
        nextBonus = 30.f + static_cast<float>(std::rand() % 30);
    }

    void ClickerComponent::OnClick()
    {
        auto& gs = ClickerGameState::Get();
        long long earned = static_cast<long long>(gs.clickPower);
        gs.AddScore(earned);
        pulseTimer = 1.f;

        Maths::Vector2f pos = GetOwner()->GetPosition();
        float ox = static_cast<float>((std::rand() % 60) - 30);
        floatingTexts.push_back({ pos.x + ox, pos.y - radius, 1.2f, earned });
    }

    void ClickerComponent::SpawnBonus()
    {
        auto& gs = ClickerGameState::Get();
        if (std::rand() % 100 < 60) { gs.bonusMultiplier = 2.f; gs.bonusTimer = 10.f; }
        else { gs.bonusMultiplier = 5.f; gs.bonusTimer = 5.f; }
        nextBonus = 30.f + static_cast<float>(std::rand() % 30);
    }

    void ClickerComponent::Update(float dt)
    {
        auto& gs = ClickerGameState::Get();
        if (gs.victory) return;

        gs.elapsedTime += dt;

        if (gs.bonusTimer > 0.f)
        {
            gs.bonusTimer -= dt;
            if (gs.bonusTimer <= 0.f) { gs.bonusTimer = 0.f; gs.bonusMultiplier = 1.f; }
        }

        bonusSpawn += dt;
        if (bonusSpawn >= nextBonus) { bonusSpawn = 0.f; SpawnBonus(); }

        gs.RecalcPerSecond();
        autoTimer += dt;
        if (autoTimer >= 1.f)
        {
            autoTimer -= 1.f;
            gs.AddScore(static_cast<long long>(gs.perSecond));
        }

        if (pulseTimer > 0.f)
        {
            pulseTimer -= dt * 4.f;
            pulseScale = 1.f + 0.12f * std::max(0.f, pulseTimer);
        }
        else pulseScale = 1.f;

        Maths::Vector2i mouse = InputModule::GetMousePosition();
        Maths::Vector2f pos = GetOwner()->GetPosition();
        float dx = static_cast<float>(mouse.x) - pos.x;
        float dy = static_cast<float>(mouse.y) - pos.y;
        bool  inCircle = std::sqrt(dx * dx + dy * dy) <= radius * pulseScale;
        bool  pressed = InputModule::GetMouseButtonDown(sf::Mouse::Button::Left);

        if (pressed && inCircle && !wasPressed) OnClick();
        wasPressed = InputModule::GetMouseButton(sf::Mouse::Button::Left);

        for (auto& ft : floatingTexts) { ft.y -= 60.f * dt; ft.lifetime -= dt; }
        floatingTexts.erase(
            std::remove_if(floatingTexts.begin(), floatingTexts.end(),
                [](const FloatingText& f) { return f.lifetime <= 0.f; }),
            floatingTexts.end());
    }

    void ClickerComponent::DrawFloatingTexts(sf::RenderWindow* window, sf::Font& font)
    {
        for (const auto& ft : floatingTexts)
        {
            float   ratio = ft.lifetime / 1.2f;
            uint8_t alpha = static_cast<uint8_t>(ratio * 255.f);
            sf::Text t(font, "+" + ClickerGameState::FormatNumber(ft.value), 22);
            t.setFillColor(sf::Color(255, 215, 0, alpha));
            t.setPosition({ ft.x, ft.y });
            window->draw(t);
        }
    }

    void ClickerComponent::Render(sf::RenderWindow* window)
    {
        Maths::Vector2f pos = GetOwner()->GetPosition();
        float           r = radius * pulseScale;
        auto& gs = ClickerGameState::Get();

        if (gs.bonusTimer > 0.f)
        {
            float pulse = 1.f + 0.15f * std::sin(gs.elapsedTime * 6.f);
            float hr = (r + 25.f) * pulse;
            sf::CircleShape bonusHalo(hr);
            bonusHalo.setOrigin({ hr, hr });
            bonusHalo.setPosition({ pos.x, pos.y });
            bonusHalo.setFillColor(gs.bonusMultiplier >= 5.f
                ? sf::Color(255, 50, 50, 80) : sf::Color(255, 200, 0, 80));
            window->draw(bonusHalo);
        }

        float hr = r + 18.f;
        sf::CircleShape halo(hr);
        halo.setOrigin({ hr, hr });
        halo.setPosition({ pos.x, pos.y });
        halo.setFillColor(sf::Color(255, 180, 0, 50));
        window->draw(halo);

        if (targetTexture)
        {
            const sf::Texture& tex = targetTexture->GetTexture();
            sf::Sprite sprite(tex);
            auto sz = tex.getSize();
            sprite.setOrigin({ sz.x / 2.f, sz.y / 2.f });
            sprite.setPosition({ pos.x, pos.y });
            float s = (r * 2.f) / static_cast<float>(sz.x);
            sprite.setScale({ s, s });
            window->draw(sprite);
        }
        else
        {
            sf::CircleShape body(r);
            body.setOrigin({ r, r });
            body.setPosition({ pos.x, pos.y });
            body.setFillColor(sf::Color(220, 140, 20));
            body.setOutlineColor(sf::Color(255, 220, 80));
            body.setOutlineThickness(4.f);
            window->draw(body);

            sf::CircleShape shine(r * 0.3f);
            shine.setOrigin({ r * 0.3f, r * 0.3f });
            shine.setPosition({ pos.x - r * 0.25f, pos.y - r * 0.25f });
            shine.setFillColor(sf::Color(255, 255, 255, 80));
            window->draw(shine);
        }
    }
}