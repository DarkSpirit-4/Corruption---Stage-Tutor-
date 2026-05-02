#include "TDSMap.h"
#include "Engine.h"
#include "Assets/Texture.h"
#include "Modules/AssetsModule.h"
#include <queue>
#include <set>
#include <cstdlib>

namespace TopDown {

    // =======================================================================
    //  Awake : chargement textures + calcul des spawn points
    // =======================================================================

    void TDSMap::Awake()
    {
        auto* assets = Engine::GetInstance()->GetModuleManager()->GetModule<AssetsModule>();
        m_grassTex = assets->LoadAsset<Texture>("tile_18.png");
        m_wallTex = assets->LoadAsset<Texture>("tile_111.png");

        BuildSpawnPoints();
    }

    // =======================================================================
    //  Rendu
    // =======================================================================

    void TDSMap::Render(sf::RenderWindow* _window)
    {
        if (!_window || !m_grassTex || !m_wallTex) return;

        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                Texture* currentTex = (m_data[y][x] == 1) ? m_wallTex : m_grassTex;
                sf::Sprite tileSprite(currentTex->GetTexture());
                tileSprite.setPosition({
                    static_cast<float>(x) * TILE_SIZE,
                    static_cast<float>(y) * TILE_SIZE
                    });
                _window->draw(tileSprite);
            }
        }
    }

    // =======================================================================
    //  IsWalkable
    // =======================================================================

    bool TDSMap::IsWalkable(float x, float y) const
    {
        int gx = static_cast<int>(x / TILE_SIZE);
        int gy = static_cast<int>(y / TILE_SIZE);
        if (gx < 0 || gx >= WIDTH || gy < 0 || gy >= HEIGHT) return false;
        return m_data[gy][gx] == 0;
    }

    // =======================================================================
    //  IsInsideRoom
    //  Utilise un BFS borne : si la zone accessible depuis (worldX,worldY)
    //  est plus petite que roomSizeThreshold cases, on considere que c'est
    //  une piece fermee (maison). Sinon c'est un couloir ouvert.
    // =======================================================================

    bool TDSMap::IsEnclosedArea(int gx, int gy, int roomSizeThreshold) const
    {
        if (gx < 0 || gx >= WIDTH || gy < 0 || gy >= HEIGHT) return false;
        if (m_data[gy][gx] != 0) return false;  // mur

        // BFS avec limite
        std::queue<std::pair<int, int>> q;
        std::set<std::pair<int, int>>   visited;

        q.push({ gx, gy });
        visited.insert({ gx, gy });

        const int dx[] = { 1, -1, 0, 0 };
        const int dy[] = { 0,  0, 1,-1 };

        int count = 0;
        while (!q.empty() && count <= roomSizeThreshold)
        {
            auto [cx, cy] = q.front(); q.pop();
            count++;
            for (int d = 0; d < 4; d++)
            {
                int nx = cx + dx[d];
                int ny = cy + dy[d];
                if (nx < 0 || nx >= WIDTH || ny < 0 || ny >= HEIGHT) continue;
                if (m_data[ny][nx] != 0) continue;
                if (visited.count({ nx, ny })) continue;
                visited.insert({ nx, ny });
                q.push({ nx, ny });
            }
        }

        // Si on a parcouru moins de cases que le seuil -> zone fermee = maison
        return count <= roomSizeThreshold;
    }

    bool TDSMap::IsInsideRoom(float worldX, float worldY) const
    {
        int gx = static_cast<int>(worldX / TILE_SIZE);
        int gy = static_cast<int>(worldY / TILE_SIZE);
        return IsEnclosedArea(gx, gy, 30);
    }

    // =======================================================================
    //  BuildPatrolWaypoints
    //  Pour un point de spawn dans un couloir, on genere 2-4 waypoints
    //  en cherchant des cases marchables dans les 4 directions cardinales.
    // =======================================================================

    std::vector<Maths::Vector2f> TDSMap::BuildPatrolWaypoints(int gx, int gy) const
    {
        std::vector<Maths::Vector2f> points;

        // Centre du spawn comme premier waypoint
        {
            Maths::Vector2f p;
            p.x = gx * TILE_SIZE + TILE_SIZE / 2.f;
            p.y = gy * TILE_SIZE + TILE_SIZE / 2.f;
            points.push_back(p);
        }

        // On cherche jusqu'a 5 cases dans chaque direction cardinale
        const int steps = 5;
        const int dirs[4][2] = { {1,0},{-1,0},{0,1},{0,-1} };

        for (auto& dir : dirs)
        {
            int nx = gx, ny = gy;
            for (int s = 1; s <= steps; s++)
            {
                nx += dir[0];
                ny += dir[1];
                if (nx < 0 || nx >= WIDTH || ny < 0 || ny >= HEIGHT) break;
                if (m_data[ny][nx] != 0) break;  // mur -> on s'arrete

                int nnx = nx + dir[0];
                int nny = ny + dir[1];
                bool nextIsWall = (nnx < 0 || nnx >= WIDTH || nny < 0 || nny >= HEIGHT)
                    || (m_data[nny][nnx] != 0);

                if (s == steps || nextIsWall)
                {
                    Maths::Vector2f p;
                    p.x = nx * TILE_SIZE + TILE_SIZE / 2.f;
                    p.y = ny * TILE_SIZE + TILE_SIZE / 2.f;
                    points.push_back(p);
                    break;
                }
            }
        }

        return points;
    }

    // =======================================================================
    //  BuildSpawnPoints
    //  Scanne la grille et collecte des cases marchables comme spawn points.
    //  On sous-echantillonne pour ne pas avoir trop de points.
    // =======================================================================

    void TDSMap::BuildSpawnPoints()
    {
        m_spawnPoints.clear();

        // On ne prend qu'une case sur N pour eviter la surdensite
        constexpr int SAMPLE_STEP = 3;

        for (int gy = 1; gy < HEIGHT - 1; gy += SAMPLE_STEP)
        {
            for (int gx = 1; gx < WIDTH - 1; gx += SAMPLE_STEP)
            {
                if (m_data[gy][gx] != 0) continue;  // mur, on saute

                TDSSpawnPoint sp;
                sp.position.x = gx * TILE_SIZE + TILE_SIZE / 2.f;
                sp.position.y = gy * TILE_SIZE + TILE_SIZE / 2.f;

                bool inRoom = IsEnclosedArea(gx, gy, 30);
                sp.zone = inRoom ? TDSZoneType::Room : TDSZoneType::Corridor;

                if (!inRoom)
                    sp.patrolPoints = BuildPatrolWaypoints(gx, gy);

                m_spawnPoints.push_back(sp);
            }
        }
    }

}