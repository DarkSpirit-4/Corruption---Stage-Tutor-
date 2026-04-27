#pragma once
#include "Core/Scene.h"
#include "Maths/Vector2.h"
#include <vector>

namespace Match3
{
    struct GemData {
        class GameObject* go = nullptr;
        int type = -1;
    };

    class Match3Scene : public Scene
    {
    public:
        // Constructeur initialisant la grille
        Match3Scene();

        // Update appelé par le moteur (le virtual doit être dans Scene.h)
        void Update(float _delta_time) const override;

    private:
        // Initialisation de la grille au démarrage
        void InitializeGrid();

        // Gère l'échange de deux gemmes et la vérification de match
        void SwapGems(int x1, int y1, int x2, int y2) const;

        // Détecte les lignes de 3 ou plus (et les détruit si _destroy est vrai)
        bool CheckMatches(bool _destroy) const;

        // Fait descendre les gemmes et remplit les vides (Nouvelle méthode !)
        void ApplyGravity() const;

        // Paramètres de la grille
        int m_gridWidth = 8;
        int m_gridHeight = 8;
        float m_cellSize = 64.0f;
        float m_spacing = 4.0f;
        Maths::Vector2f m_startPos = { 200.0f, 50.0f };

        // Variables d'état (mutable car modifiées dans des méthodes const)
        mutable std::vector<std::vector<GemData>> m_grid;
        mutable class GameObject* m_firstSelected = nullptr;
        mutable int m_selX = -1, m_selY = -1;
    };
}