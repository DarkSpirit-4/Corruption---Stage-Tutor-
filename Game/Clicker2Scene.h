#pragma once
#include "Core/Scene.h"
#include <SFML/Graphics/View.hpp>

namespace Clicker2 {
    class Clicker2Scene final : public Scene {
    public:
        Clicker2Scene();
        virtual ~Clicker2Scene() override = default;

        // Signature EXACTE pour ton moteur (avec float et const)
        void Update(float _delta_time) const override;

    private:
        // mutable permet à la fonction Update const de modifier la vue
        mutable sf::View m_uiView;
    };
}