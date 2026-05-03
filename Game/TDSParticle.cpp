#include "TDSParticle.h"
#include "TDSParticle.h"
#include "Core/GameObject.h"
#include <cmath>
#include <cstdlib>

static constexpr float PI = 3.14159265f;

namespace TopDown {

    static float RandF(float min, float max)
    {
        return min + (max - min) * (std::rand() % 1000) / 1000.f;
    }

    void TDSParticleSystem::EmitBlood(Maths::Vector2f pos, int count)
    {
        for (int i = 0; i < count; i++)
        {
            Particle p;
            float angle = RandF(0.f, 2.f * PI);
            float speed = RandF(40.f, 150.f);
            p.pos = pos;
           p.vel = Maths::Vector2f(std::cos(angle) * speed, std::sin(angle) * speed);
            p.lifetime = RandF(0.2f, 0.5f);
            p.maxLifetime = p.lifetime;
            p.color = sf::Color(
                static_cast<uint8_t>(RandF(180, 220)),
                static_cast<uint8_t>(RandF(0, 30)),
                static_cast<uint8_t>(RandF(0, 20))
            );
            p.radius = RandF(2.f, 5.f);
            particles.push_back(p);
        }
    }

    void TDSParticleSystem::EmitExplosion(Maths::Vector2f pos, int count)
    {
        for (int i = 0; i < count; i++)
        {
            Particle p;
            float angle = RandF(0.f, 2.f * PI);
            float speed = RandF(60.f, 220.f);
            p.pos = pos;
            p.vel = Maths::Vector2f(std::cos(angle) * speed, std::sin(angle) * speed);
            p.lifetime = RandF(0.3f, 0.8f);
            p.maxLifetime = p.lifetime;
            p.color = sf::Color(
                static_cast<uint8_t>(RandF(220, 255)),
                static_cast<uint8_t>(RandF(100, 180)),
                0
            );
            p.radius = RandF(3.f, 8.f);
            particles.push_back(p);
        }
    }

    void TDSParticleSystem::Update(float dt)
    {
        for (auto& p : particles)
        {
            p.pos.x += p.vel.x * dt;
            p.pos.y += p.vel.y * dt;
            p.vel.x *= 0.92f;   // friction
            p.vel.y *= 0.92f;
            p.lifetime -= dt;
        }

        // Supprime les particules mortes
        particles.erase(
            std::remove_if(particles.begin(), particles.end(),
                [](const Particle& p) { return p.lifetime <= 0.f; }),
            particles.end()
        );
    }

    void TDSParticleSystem::Render(sf::RenderWindow* window)
    {
        for (const auto& p : particles)
        {
            float ratio = p.lifetime / p.maxLifetime;
            sf::Color col = p.color;
            col.a = static_cast<uint8_t>(ratio * 220.f);

            float r = p.radius * ratio;
            if (r < 0.5f) continue;

            sf::CircleShape c(r);
            c.setOrigin({ r, r });
            c.setPosition({ p.pos.x, p.pos.y });
            c.setFillColor(col);
            window->draw(c);
        }
    }

}