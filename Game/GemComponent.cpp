#include "GemComponent.h"
#include "Core/GameObject.h"
#include "Assets/Texture.h"
#include <cmath>

static constexpr float PI = 3.14159265f;

namespace Match3 {

    // Effet de rebond
    static float EaseOutElastic(float t)
    {
        if (t <= 0.f) return 0.f;
        if (t >= 1.f) return 1.f;
        float c4 = (2.f * PI) / 3.f;
        return std::pow(2.f, -10.f * t) * std::sin((t * 10.f - 0.75f) * c4) + 1.f;
    }

    // Shrink Destruction
    static float EaseInBack(float t)
    {
        float c1 = 1.70158f;
        float c3 = c1 + 1.f;
        return c3 * t * t * t - c1 * t * t;
    }

    void GemComponent::StartSpawnAnimation()
    {
        spawnTimer = 0.f;
        isSpawning = true;
    }

    void GemComponent::StartDestroyAnimation()
    {
        destroyTimer = 0.f;
        isDestroying = true;
    }

    void GemComponent::Update(float dt)
    {
        if (isSpawning)
        {
            spawnTimer += dt;
            if (spawnTimer >= spawnDuration)
            {
                spawnTimer = spawnDuration;
                isSpawning = false;
            }
        }

        if (isDestroying)
        {
            destroyTimer += dt;
            if (destroyTimer >= destroyDuration)
            {
                destroyTimer = destroyDuration;
                isDestroying = false;
                GetOwner()->MarkForDeletion();
            }
        }
    }

    void GemComponent::Render(sf::RenderWindow* window)
    {
        GameObject* owner = GetOwner();
        if (!owner || !texture) return;

        sf::Vector2f pos(owner->GetPosition().x, owner->GetPosition().y);
        sf::Vector2f sz(owner->GetScale().x, owner->GetScale().y);

        const sf::Texture& tex = texture->GetTexture();
        sf::Vector2u        texSz = tex.getSize();

        // Calcul scale et alpha selon l'état
        float scaleMultiplier = 1.f;
        uint8_t alpha = 255;

        if (isSpawning)
        {
            float t = spawnTimer / spawnDuration;
            float e = EaseOutElastic(t);
            scaleMultiplier = e;
            alpha = static_cast<uint8_t>(std::min(1.f, t * 3.f) * 255.f);
        }

        if (isDestroying)
        {
            float t = destroyTimer / destroyDuration;
            float e = EaseInBack(t);
            scaleMultiplier = 1.f - e;
            alpha = static_cast<uint8_t>((1.f - t) * 255.f);
        }

        // Taille finale avec scale
        float finalW = sz.x * scaleMultiplier;
        float finalH = sz.y * scaleMultiplier;

        float offX = (sz.x - finalW) * 0.5f;
        float offY = (sz.y - finalH) * 0.5f;

        sf::Vector2f finalPos(pos.x + offX, pos.y + offY);

        if (finalW <= 0.f || finalH <= 0.f) return;

        // Ombre
        if (!isSpawning && !isDestroying)
        {
            sf::RectangleShape shadow(sf::Vector2f(finalW, finalH));
            shadow.setPosition(sf::Vector2f(finalPos.x + 4.f, finalPos.y + 4.f));
            shadow.setFillColor(sf::Color(0, 0, 0, static_cast<uint8_t>(60 * alpha / 255)));
            window->draw(shadow);
        }

        // Fond coloré de la gemme
        static const sf::Color gemColors[5] = {
            sf::Color(220, 80,  80,  200),
            sf::Color(80,  180, 80,  200),
            sf::Color(80,  120, 220, 200),
            sf::Color(220, 160, 40,  200),
            sf::Color(160, 60,  200, 200),
        };
        sf::Color baseColor = (type >= 0 && type < 5) ? gemColors[type] : sf::Color::White;
        baseColor.a = alpha;

        sf::RectangleShape bg(sf::Vector2f(finalW, finalH));
        bg.setPosition(finalPos);
        bg.setFillColor(sf::Color(baseColor.r / 3, baseColor.g / 3, baseColor.b / 3, alpha / 2));
        bg.setOutlineColor(sf::Color(baseColor.r, baseColor.g, baseColor.b, alpha));
        bg.setOutlineThickness(2.f);
        window->draw(bg);

        // Sprite
        float scaleX = finalW / static_cast<float>(texSz.x);
        float scaleY = finalH / static_cast<float>(texSz.y);

        sf::Sprite sprite(tex);
        sprite.setPosition(finalPos);
        sprite.setScale(sf::Vector2f(scaleX, scaleY));
        sprite.setColor(sf::Color(255, 255, 255, alpha));
        window->draw(sprite);

        // Reflet
        if (!isSpawning && !isDestroying)
        {
            sf::RectangleShape highlight(sf::Vector2f(finalW * 0.4f, finalH * 0.08f));
            highlight.setPosition(sf::Vector2f(finalPos.x + finalW * 0.1f, finalPos.y + finalH * 0.06f));
            highlight.setFillColor(sf::Color(255, 255, 255, 60));
            window->draw(highlight);
        }

        // Sélection
        if (isSelected && !isSpawning && !isDestroying)
        {
            sf::RectangleShape glow(sf::Vector2f(sz.x + 10.f, sz.y + 10.f));
            glow.setPosition(sf::Vector2f(pos.x - 5.f, pos.y - 5.f));
            glow.setFillColor(sf::Color::Transparent);
            glow.setOutlineColor(sf::Color(255, 240, 50, 230));
            glow.setOutlineThickness(4.f);
            window->draw(glow);

            sf::RectangleShape inner(sf::Vector2f(sz.x, sz.y));
            inner.setPosition(pos);
            inner.setFillColor(sf::Color(255, 255, 255, 30));
            window->draw(inner);
        }
    }

}