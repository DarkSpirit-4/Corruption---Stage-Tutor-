#pragma once
#include "Core/Scene.h"
#include "Maths/Vector2.h"
#include "Match3GameState.h"
#include "Match3HUDComponent.h"
#include "Assets/Texture.h"
#include <array>
#include <vector>

namespace Match3 {

    struct GemData {

        class GameObject* go = nullptr;
        int type = -1;
    };

    class Match3Scene : public Scene
    {
    public:
        Match3Scene();

        void Update(float _delta_time) const override;

    private:
        void InitializeGrid();

        void SwapGems(int x1, int y1, int x2, int y2) const;

        bool CheckMatches(bool _destroy) const;

        void ApplyGravity() const;

        GameObject* SpawnGem(int x, int y, int type, float worldX, float worldY) const;
        bool WouldCreateMatch(int x, int y, int type) const;

        // Paramètres de la grille
        int m_gridWidth = 8;
        int m_gridHeight = 8;
        float m_cellSize = 64.0f;
        float m_spacing = 4.0f;
        Maths::Vector2f m_startPos = { 200.0f, 50.0f };

        // Variables d'état
        mutable std::vector<std::vector<GemData>> m_grid;
        mutable class GameObject* m_firstSelected = nullptr;
        mutable int m_selX = -1, m_selY = -1;

        mutable Match3HUDComponent* m_hud = nullptr;
        std::array<Texture*, 5> m_textures{};
    };
}