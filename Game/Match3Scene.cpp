#include "Match3Scene.h"
#include "GemComponent.h"
#include "RectangleShapeRenderer.h"
#include "InputModule.h"
#include "Engine.h"
#include "Core/GameObject.h"
#include "ModuleManager.h"
#include "AssetsModule.h"
#include "Assets/Texture.h"
#include "Match3GameState.h"
#include "Match3HUDComponent.h"

#include <iostream>
#include <algorithm>
#include <cmath>

namespace Match3 {

    static const char* s_texNames[5] = {
        "panda.png", "parrot.png",  "penguin.png",
        "pig.png",   "snake.png"
    };

    Match3Scene::Match3Scene() : Scene("Match3Scene", true)
    {
        Match3GameState::Get().Reset();

        AssetsModule* assets = Engine::GetInstance()
            ->GetModuleManager()->GetModule<AssetsModule>();
        for (int i = 0; i < 5; ++i)
            m_textures[i] = assets->LoadAsset<Texture>(s_texNames[i]);

        m_grid.resize(m_gridHeight, std::vector<GemData>(m_gridWidth));
        InitializeGrid();

        float gridTotalW = m_gridWidth * (m_cellSize + m_spacing);
        float hudX = m_startPos.x + gridTotalW + 10.f;
        GameObject* hudObj = CreateGameObject("HUD");
        m_hud = hudObj->CreateComponent<Match3HUDComponent>();
        m_hud->panelX = hudX;
        m_hud->panelW = 185.f;
        m_hud->winH = 600.f;

        GameObject* bgObj = CreateGameObject("GridBG");
        bgObj->SetPosition(Maths::Vector2f(m_startPos.x - 8.f, m_startPos.y - 8.f));
        float bgW = m_gridWidth * (m_cellSize + m_spacing) + 12.f;
        float bgH = m_gridHeight * (m_cellSize + m_spacing) + 12.f;
        bgObj->SetScale(Maths::Vector2f(bgW, bgH));
        auto* bgRect = bgObj->CreateComponent<RectangleShapeRenderer>();
        bgRect->SetColor(sf::Color(25, 25, 50, 220));
    }

    bool Match3Scene::WouldCreateMatch(int x, int y, int type) const
    {
        if (x >= 2 && m_grid[y][x - 1].type == type && m_grid[y][x - 2].type == type)
            return true;
        if (y >= 2 && m_grid[y - 1][x].type == type && m_grid[y - 2][x].type == type)
            return true;
        return false;
    }

    GameObject* Match3Scene::SpawnGem(int x, int y, int type, float worldX, float worldY) const
    {
        auto* self = const_cast<Match3Scene*>(this);
        GameObject* gem = self->CreateGameObject("Gem_" + std::to_string(x) + "_" + std::to_string(y));
        gem->SetPosition(Maths::Vector2f(worldX, worldY));
        gem->SetScale(Maths::Vector2f(m_cellSize, m_cellSize));

        auto* gc = gem->CreateComponent<GemComponent>();
        gc->gridX = x;
        gc->gridY = y;
        gc->type = type;
        gc->targetPos = Maths::Vector2f(worldX, worldY);
        gc->isMoving = false;
        gc->texture = m_textures[type];
        gc->StartSpawnAnimation();
        return gem;
    }

    void Match3Scene::InitializeGrid()
    {
        for (int y = 0; y < m_gridHeight; ++y)
            for (int x = 0; x < m_gridWidth; ++x)
            {
                int type;
                do { type = std::rand() % 5; } while (WouldCreateMatch(x, y, type));

                float posX = m_startPos.x + x * (m_cellSize + m_spacing);
                float posY = m_startPos.y + y * (m_cellSize + m_spacing);
                GameObject* gem = SpawnGem(x, y, type, posX, posY);
                m_grid[y][x].go = gem;
                m_grid[y][x].type = type;
            }
    }

    void Match3Scene::Update(float _delta_time) const
    {
        Scene::Update(_delta_time);

        Match3GameState& gs = Match3GameState::Get();
        if (!gs.gameOver) {
            gs.timeLeft -= _delta_time;
            if (gs.timeLeft <= 0.f) { gs.timeLeft = 0.f; gs.gameOver = true; return; }
        }
        else return;

        bool aGemIsMoving = false;
        for (int y = 0; y < m_gridHeight; ++y)
            for (int x = 0; x < m_gridWidth; ++x)
            {
                GameObject* go = m_grid[y][x].go;
                if (!go) continue;
                auto* comp = go->GetComponent<GemComponent>();
                if (comp && comp->isMoving) {
                    aGemIsMoving = true;
                    Maths::Vector2f currentPos = go->GetPosition();
                    Maths::Vector2f diff = comp->targetPos - currentPos;
                    float dist = std::sqrt(diff.x * diff.x + diff.y * diff.y);
                    if (dist > 0.5f)
                        go->SetPosition(currentPos + diff * (comp->speed * _delta_time));
                    else { go->SetPosition(comp->targetPos); comp->isMoving = false; }
                }


                if (comp) comp->Update(_delta_time);


            }

        if (!aGemIsMoving && InputModule::GetMouseButtonDown(sf::Mouse::Button::Left))
        {
            Maths::Vector2i mouse = InputModule::GetMousePosition();
            for (int y = 0; y < m_gridHeight; ++y)
                for (int x = 0; x < m_gridWidth; ++x)
                {
                    GameObject* go = m_grid[y][x].go;
                    if (!go) continue;
                    Maths::Vector2f pos = go->GetPosition();
                    if (mouse.x >= pos.x && mouse.x <= pos.x + m_cellSize &&
                        mouse.y >= pos.y && mouse.y <= pos.y + m_cellSize)
                    {
                        if (!m_firstSelected)
                        {
                            m_firstSelected = go;
                            m_selX = x; m_selY = y;

                            auto* gc = go->GetComponent<GemComponent>();
                            if (gc) gc->isSelected = true;
                            go->SetScale(Maths::Vector2f(m_cellSize * 1.05f, m_cellSize * 1.05f));
                        }
                        else
                        {
                            // Déselectionner la gemme précédente
                            auto* gc = m_firstSelected->GetComponent<GemComponent>();
                            if (gc) gc->isSelected = false;
                            m_firstSelected->SetScale(Maths::Vector2f(m_cellSize, m_cellSize));

                            int d = std::abs(x - m_selX) + std::abs(y - m_selY);
                            if (d == 1) SwapGems(m_selX, m_selY, x, y);

                            m_firstSelected = nullptr;
                        }
                        return;
                    }
                }
            // Clic hors grille = déselectionner
            if (m_firstSelected)
            {

                auto* gc = m_firstSelected->GetComponent<GemComponent>();
                if (gc) gc->isSelected = false;
                m_firstSelected->SetScale(Maths::Vector2f(m_cellSize, m_cellSize));
                m_firstSelected = nullptr;
            }
        }
    }

    void Match3Scene::SwapGems(int x1, int y1, int x2, int y2) const
    {
        GameObject* tempGo = m_grid[y1][x1].go;
        int         tempType = m_grid[y1][x1].type;
        m_grid[y1][x1].go = m_grid[y2][x2].go;
        m_grid[y1][x1].type = m_grid[y2][x2].type;
        m_grid[y2][x2].go = tempGo;
        m_grid[y2][x2].type = tempType;

        if (CheckMatches(true))
        {
            for (int y = 0; y < m_gridHeight; ++y)
                for (int x = 0; x < m_gridWidth; ++x)
                    if (m_grid[y][x].go)
                    {
                        auto* comp = m_grid[y][x].go->GetComponent<GemComponent>();
                        comp->targetPos = Maths::Vector2f(
                            m_startPos.x + x * (m_cellSize + m_spacing),
                            m_startPos.y + y * (m_cellSize + m_spacing));
                        comp->isMoving = true;
                    }
            do { ApplyGravity(); } while (CheckMatches(true));

            Match3GameState::Get().ResetCombo();
        }
        else
        {
            tempGo = m_grid[y1][x1].go;
            tempType = m_grid[y1][x1].type;
            m_grid[y1][x1].go = m_grid[y2][x2].go;
            m_grid[y1][x1].type = m_grid[y2][x2].type;
            m_grid[y2][x2].go = tempGo;
            m_grid[y2][x2].type = tempType;
        }
    }

    void Match3Scene::ApplyGravity() const
    {
        for (int x = 0; x < m_gridWidth; ++x)
        {
            int emptySlots = 0;
            for (int y = m_gridHeight - 1; y >= 0; --y)
            {
                if (m_grid[y][x].type == -1)
                    emptySlots++;
                else if (emptySlots > 0)
                {
                    m_grid[y + emptySlots][x].go = m_grid[y][x].go;
                    m_grid[y + emptySlots][x].type = m_grid[y][x].type;
                    m_grid[y][x].go = nullptr;
                    m_grid[y][x].type = -1;
                    auto* comp = m_grid[y + emptySlots][x].go->GetComponent<GemComponent>();
                    comp->targetPos = Maths::Vector2f(
                        m_startPos.x + x * (m_cellSize + m_spacing),
                        m_startPos.y + (y + emptySlots) * (m_cellSize + m_spacing));
                    comp->isMoving = true;
                }
            }
            for (int y = 0; y < emptySlots; ++y)
            {
                float posX = m_startPos.x + x * (m_cellSize + m_spacing);
                float targetY = m_startPos.y + y * (m_cellSize + m_spacing);

                int type = std::rand() % 5;
                GameObject* gem = const_cast<Match3Scene*>(this)->CreateGameObject(
                    "Gem_New_" + std::to_string(x) + "_" + std::to_string(y));
                gem->SetPosition(Maths::Vector2f(posX, m_startPos.y - 200.f));
                gem->SetScale(Maths::Vector2f(m_cellSize, m_cellSize));

                auto* gc = gem->CreateComponent<GemComponent>();
                gc->gridX = x;
                gc->gridY = y;
                gc->targetPos = Maths::Vector2f(posX, targetY);
                gc->isMoving = true;
                gc->speed = 12.f;
                gc->type = type;
                gc->StartSpawnAnimation();
                gc->spawnDuration = 0.25f;

                gc->texture = m_textures[type];

                m_grid[y][x].go = gem;
                m_grid[y][x].type = type;
            }
        }
    }

    bool Match3Scene::CheckMatches(bool _destroy) const
    {
        std::vector<std::pair<int, int>> matches;
        for (int y = 0; y < m_gridHeight; ++y)
            for (int x = 0; x < m_gridWidth - 2; ++x)
            {
                int type = m_grid[y][x].type;
                if (type != -1 && type == m_grid[y][x + 1].type && type == m_grid[y][x + 2].type)
                {
                    matches.push_back({ x,y }); matches.push_back({ x + 1,y }); matches.push_back({ x + 2,y });
                }
            }
        for (int x = 0; x < m_gridWidth; ++x)
            for (int y = 0; y < m_gridHeight - 2; ++y)
            {
                int type = m_grid[y][x].type;
                if (type != -1 && type == m_grid[y + 1][x].type && type == m_grid[y + 2][x].type)
                {
                    matches.push_back({ x,y }); matches.push_back({ x,y + 1 }); matches.push_back({ x,y + 2 });
                }
            }
        if (matches.empty()) return false;
        if (_destroy)
        {

            int destroyed = 0;
            for (auto& pos : matches)
            {
                GameObject* go = m_grid[pos.second][pos.first].go;
                if (go)
                {
                    auto* gc = go->GetComponent<GemComponent>();
                    if (gc)
                    {
                        gc->StartDestroyAnimation();
                    }
                    else
                    {
                        go->MarkForDeletion();
                    }

                    m_grid[pos.second][pos.first].go = nullptr;
                    m_grid[pos.second][pos.first].type = -1;
                    m_grid[pos.second][pos.first].go = nullptr;
                    m_grid[pos.second][pos.first].type = -1;
                    destroyed++;
                }
            }
            if (destroyed > 0)
            {
                Match3GameState::Get().AddMatch(destroyed);
                if (m_hud) m_hud->NotifyMatch(destroyed);
            }
        }
        return true;
    }

}