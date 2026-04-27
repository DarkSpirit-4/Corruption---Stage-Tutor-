#include "Match3Scene.h"
#include "GemComponent.h"
#include "RectangleShapeRenderer.h"
#include "InputModule.h"
#include "Engine.h"
#include "Core/GameObject.h"
#include <iostream>
#include <algorithm>
#include <cmath>

namespace Match3
{
    Match3Scene::Match3Scene() : Scene("Match3Scene", true)
    {
        m_grid.resize(m_gridHeight, std::vector<GemData>(m_gridWidth));
        InitializeGrid();
    }

    void Match3Scene::InitializeGrid()
    {
        for (int y = 0; y < m_gridHeight; ++y) {
            for (int x = 0; x < m_gridWidth; ++x) {
                GameObject* gem = CreateGameObject("Gem_" + std::to_string(x) + "_" + std::to_string(y));

                float posX = m_startPos.x + x * (m_cellSize + m_spacing);
                float posY = m_startPos.y + y * (m_cellSize + m_spacing);

                gem->SetPosition(Maths::Vector2f(posX, posY));
                gem->SetScale(Maths::Vector2f(m_cellSize, m_cellSize));

                auto* gemComp = gem->CreateComponent<GemComponent>();
                gemComp->gridX = x;
                gemComp->gridY = y;
                gemComp->targetPos = Maths::Vector2f(posX, posY);
                gemComp->isMoving = false;

                int type;
                do {
                    type = std::rand() % 5;
                } while (
                    (x >= 2 && m_grid[y][x - 1].type == type && m_grid[y][x - 2].type == type) ||
                    (y >= 2 && m_grid[y - 1][x].type == type && m_grid[y - 2][x].type == type)
                    );

                gemComp->type = type;
                m_grid[y][x].go = gem;
                m_grid[y][x].type = type;

                auto* rect = gem->CreateComponent<RectangleShapeRenderer>();
                if (type == 0) rect->SetColor(sf::Color::Red);
                else if (type == 1) rect->SetColor(sf::Color::Blue);
                else if (type == 2) rect->SetColor(sf::Color::Green);
                else if (type == 3) rect->SetColor(sf::Color::Yellow);
                else if (type == 4) rect->SetColor(sf::Color::Magenta);
            }
        }
    }

    void Match3Scene::Update(float _delta_time) const
    {
        Scene::Update(_delta_time);

        bool aGemIsMoving = false;
        for (int y = 0; y < m_gridHeight; ++y) {
            for (int x = 0; x < m_gridWidth; ++x) {
                GameObject* go = m_grid[y][x].go;
                if (!go) continue;

                auto* comp = go->GetComponent<GemComponent>();
                if (comp && comp->isMoving) {
                    aGemIsMoving = true;
                    Maths::Vector2f currentPos = go->GetPosition();
                    Maths::Vector2f diff = comp->targetPos - currentPos;
                    float dist = std::sqrt(diff.x * diff.x + diff.y * diff.y);

                    if (dist > 0.5f) {
                        go->SetPosition(currentPos + diff * (comp->speed * _delta_time));
                    }
                    else {
                        go->SetPosition(comp->targetPos);
                        comp->isMoving = false;
                    }
                }
            }
        }

        if (!aGemIsMoving && InputModule::GetMouseButtonDown(sf::Mouse::Button::Left))
        {
            Maths::Vector2i mouse = InputModule::GetMousePosition();
            for (int y = 0; y < m_gridHeight; ++y) {
                for (int x = 0; x < m_gridWidth; ++x) {
                    GameObject* go = m_grid[y][x].go;
                    if (!go) continue;

                    Maths::Vector2f pos = go->GetPosition();
                    if (mouse.x >= pos.x && mouse.x <= pos.x + m_cellSize &&
                        mouse.y >= pos.y && mouse.y <= pos.y + m_cellSize)
                    {
                        if (!m_firstSelected) {
                            m_firstSelected = go;
                            m_selX = x; m_selY = y;
                            go->SetScale(Maths::Vector2f(m_cellSize * 1.1f, m_cellSize * 1.1f));
                        }
                        else {
                            int dist = std::abs(x - m_selX) + std::abs(y - m_selY);
                            if (dist == 1) {
                                SwapGems(m_selX, m_selY, x, y);
                            }
                            if (m_firstSelected)
                                m_firstSelected->SetScale(Maths::Vector2f(m_cellSize, m_cellSize));
                            m_firstSelected = nullptr;
                        }
                        return;
                    }
                }
            }
        }
    }

    void Match3Scene::SwapGems(int x1, int y1, int x2, int y2) const
    {
        // Echange
        GameObject* tempGo = m_grid[y1][x1].go;
        int tempType = m_grid[y1][x1].type;

        m_grid[y1][x1].go = m_grid[y2][x2].go;
        m_grid[y1][x1].type = m_grid[y2][x2].type;

        m_grid[y2][x2].go = tempGo;
        m_grid[y2][x2].type = tempType;

        if (CheckMatches(true)) {
            for (int y = 0; y < m_gridHeight; ++y) {
                for (int x = 0; x < m_gridWidth; ++x) {
                    if (m_grid[y][x].go) {
                        auto* comp = m_grid[y][x].go->GetComponent<GemComponent>();
                        comp->targetPos = Maths::Vector2f(m_startPos.x + x * (m_cellSize + m_spacing),
                            m_startPos.y + y * (m_cellSize + m_spacing));
                        comp->isMoving = true;
                    }
                }
            }
            do {
                ApplyGravity();
            } while (CheckMatches(true));
        }
        else {
            // Annulation de l'échange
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
                {
                    emptySlots++;
                }
                else if (emptySlots > 0)
                {
                    m_grid[y + emptySlots][x].go = m_grid[y][x].go;
                    m_grid[y + emptySlots][x].type = m_grid[y][x].type;

                    m_grid[y][x].go = nullptr;
                    m_grid[y][x].type = -1;

                    auto* comp = m_grid[y + emptySlots][x].go->GetComponent<GemComponent>();
                    comp->targetPos = Maths::Vector2f(m_startPos.x + x * (m_cellSize + m_spacing),
                        m_startPos.y + (y + emptySlots) * (m_cellSize + m_spacing));
                    comp->isMoving = true;
                }
            }

            for (int y = 0; y < emptySlots; ++y)
            {
                GameObject* gem = const_cast<Match3Scene*>(this)->CreateGameObject("Gem_New_" + std::to_string(x) + "_" + std::to_string(y));

                float posX = m_startPos.x + x * (m_cellSize + m_spacing);
                float targetY = m_startPos.y + y * (m_cellSize + m_spacing);

                gem->SetPosition(Maths::Vector2f(posX, m_startPos.y - 200.0f));
                gem->SetScale(Maths::Vector2f(m_cellSize, m_cellSize));

                auto* gemComp = gem->CreateComponent<GemComponent>();
                gemComp->gridX = x;
                gemComp->gridY = y;
                gemComp->targetPos = Maths::Vector2f(posX, targetY);
                gemComp->isMoving = true;
                gemComp->speed = 12.0f;

                int type = std::rand() % 5;
                gemComp->type = type;
                m_grid[y][x].go = gem;
                m_grid[y][x].type = type;

                auto* rect = gem->CreateComponent<RectangleShapeRenderer>();
                if (type == 0) rect->SetColor(sf::Color::Red);
                else if (type == 1) rect->SetColor(sf::Color::Blue);
                else if (type == 2) rect->SetColor(sf::Color::Green);
                else if (type == 3) rect->SetColor(sf::Color::Yellow);
                else rect->SetColor(sf::Color::Magenta);
            }
        }
    }

    bool Match3Scene::CheckMatches(bool _destroy) const
    {
        std::vector<std::pair<int, int>> matches;
        for (int y = 0; y < m_gridHeight; ++y) {
            for (int x = 0; x < m_gridWidth - 2; ++x) {
                int type = m_grid[y][x].type;
                if (type != -1 && type == m_grid[y][x + 1].type && type == m_grid[y][x + 2].type) {
                    matches.push_back({ x, y }); matches.push_back({ x + 1, y }); matches.push_back({ x + 2, y });
                }
            }
        }
        for (int x = 0; x < m_gridWidth; ++x) {
            for (int y = 0; y < m_gridHeight - 2; ++y) {
                int type = m_grid[y][x].type;
                if (type != -1 && type == m_grid[y + 1][x].type && type == m_grid[y + 2][x].type) {
                    matches.push_back({ x, y }); matches.push_back({ x, y + 1 }); matches.push_back({ x, y + 2 });
                }
            }
        }
        if (matches.empty()) return false;
        if (_destroy) {
            for (auto& pos : matches) {
                GameObject* go = m_grid[pos.second][pos.first].go;
                if (go) {
                    go->MarkForDeletion();
                    m_grid[pos.second][pos.first].go = nullptr;
                    m_grid[pos.second][pos.first].type = -1;
                }
            }
        }
        return true;
    }
}