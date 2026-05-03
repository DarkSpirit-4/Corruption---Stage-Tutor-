#pragma once
#include "Core/Component.h"
#include "Maths/Vector2.h"
#include <SFML/Graphics.hpp>
#include <vector>

namespace TopDown {

    struct Particle
    {
        Maths::Vector2f pos;
        Maths::Vector2f vel;
        float           lifetime;
        float           maxLifetime;
        sf::Color       color;
        float           radius;
    };

    class TDSParticleSystem : public Component
    {
    public:
        void Update(float dt) override;
        void Render(sf::RenderWindow* window) override;

        void EmitBlood(Maths::Vector2f pos, int count = 8);
        void EmitExplosion(Maths::Vector2f pos, int count = 16);

        bool IsEmpty() const { return particles.empty(); }

    private:
        std::vector<Particle> particles;
    };

}