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
        m_wall2Tex = assets->LoadAsset<Texture>("tile_138.png");
        m_wall3Tex = assets->LoadAsset<Texture>("tile_109.png");
        m_wall4Tex = assets->LoadAsset<Texture>("tile_110.png");
        m_wall5Tex = assets->LoadAsset<Texture>("tile_136.png");
        m_wall6Tex = assets->LoadAsset<Texture>("tile_137.png");
        m_waterTex = assets->LoadAsset<Texture>("tile_19.png");
        m_floorTex = assets->LoadAsset<Texture>("tile_96.png");
        BuildSpawnPoints();
    }

    // =======================================================================
    //  Rendu
    // =======================================================================

    void TDSMap::Render(sf::RenderWindow* _window)
    {
        if (!_window) return;
        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                int id = m_data[y][x];
                Texture* tex = nullptr;
                switch (id)
                {
                case 0: tex = m_grassTex; break;
                case 1: tex = m_wallTex;  break;
                case 2: tex = m_wall2Tex; break;
                case 3: tex = m_wall3Tex; break;
                case 4: tex = m_wall4Tex; break;
                case 5: tex = m_wall5Tex; break;
                case 6: tex = m_wall6Tex; break;
                case 8: tex = m_floorTex; break;
                case 9: tex = m_waterTex; break;
                default: tex = m_grassTex; break;
                }
                if (!tex) continue;
                sf::Sprite tileSprite(tex->GetTexture());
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

    // Remplacer IsWalkable :
    bool TDSMap::IsWalkable(float x, float y) const
    {
        int gx = static_cast<int>(x / TILE_SIZE);
        int gy = static_cast<int>(y / TILE_SIZE);
        if (gx < 0 || gx >= WIDTH || gy < 0 || gy >= HEIGHT) return false;
        int id = m_data[gy][gx];
        // Murs (1-6) et eau (9) bloquent tout
        return (id == 0 || id == 8);
    }

    // Ajouter IsWater :
    bool TDSMap::IsWater(float x, float y) const
    {
        int gx = static_cast<int>(x / TILE_SIZE);
        int gy = static_cast<int>(y / TILE_SIZE);
        if (gx < 0 || gx >= WIDTH || gy < 0 || gy >= HEIGHT) return false;
        return m_data[gy][gx] == 9;
    }

    // Ajouter IsSolid (mur OU eau) :
    bool TDSMap::IsSolid(float x, float y) const
    {
        int gx = static_cast<int>(x / TILE_SIZE);
        int gy = static_cast<int>(y / TILE_SIZE);
        if (gx < 0 || gx >= WIDTH || gy < 0 || gy >= HEIGHT) return true;
        int id = m_data[gy][gx];
        return (id != 0 && id != 8); // tout sauf herbe et sol est solide
    }

    // =======================================================================
    //  IsInsideRoom
    //  Utilise un BFS borne : si la zone accessible depuis (worldX,worldY)
    //  est plus petite que roomSizeThreshold cases, on considere que c'est
    //  une piece fermee (maison). Sinon c'est un couloir ouvert.
    // =======================================================================

    // Mettre à jour IsEnclosedArea pour que id 8 compte comme walkable :
    bool TDSMap::IsEnclosedArea(int gx, int gy, int roomSizeThreshold) const
    {
        if (gx < 0 || gx >= WIDTH || gy < 0 || gy >= HEIGHT) return false;
        int id = m_data[gy][gx];
        if (id != 0 && id != 8) return false;  // mur ou eau -> pas une pièce

        std::queue<std::pair<int, int>> q;
        std::set<std::pair<int, int>>   visited;
        q.push({ gx, gy });
        visited.insert({ gx, gy });
        const int dx[] = { 1,-1,0,0 };
        const int dy[] = { 0,0,1,-1 };
        int count = 0;
        while (!q.empty() && count <= roomSizeThreshold)
        {
            auto [cx, cy] = q.front(); q.pop();
            count++;
            for (int d = 0; d < 4; d++)
            {
                int nx = cx + dx[d], ny = cy + dy[d];
                if (nx < 0 || nx >= WIDTH || ny < 0 || ny >= HEIGHT) continue;
                int nid = m_data[ny][nx];
                if (nid != 0 && nid != 8) continue;  // mur ou eau = frontière
                if (visited.count({ nx, ny })) continue;
                visited.insert({ nx, ny });
                q.push({ nx, ny });
            }
        }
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

// Mettre à jour BuildPatrolWaypoints pour traiter eau comme un mur :
    std::vector<Maths::Vector2f> TDSMap::BuildPatrolWaypoints(int gx, int gy) const
    {
        std::vector<Maths::Vector2f> points;
        points.push_back({
            gx * TILE_SIZE + TILE_SIZE / 2.f,
            gy * TILE_SIZE + TILE_SIZE / 2.f
            });
        const int steps = 5;
        const int dirs[4][2] = { {1,0},{-1,0},{0,1},{0,-1} };
        for (auto& dir : dirs)
        {
            int nx = gx, ny = gy;
            for (int s = 1; s <= steps; s++)
            {
                nx += dir[0]; ny += dir[1];
                if (nx < 0 || nx >= WIDTH || ny < 0 || ny >= HEIGHT) break;
                int nid = m_data[ny][nx];
                if (nid != 0 && nid != 8) break;  // eau ou mur = stop
                int nnx = nx + dir[0], nny = ny + dir[1];
                int nnid = (nnx < 0 || nnx >= WIDTH || nny < 0 || nny >= HEIGHT)
                    ? 1 : m_data[nny][nnx];
                bool nextBlocked = (nnid != 0 && nnid != 8);
                if (s == steps || nextBlocked)
                {
                    points.push_back({
                        nx * TILE_SIZE + TILE_SIZE / 2.f,
                        ny * TILE_SIZE + TILE_SIZE / 2.f
                        });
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
        constexpr int SAMPLE_STEP = 3;
        for (int gy = 1; gy < HEIGHT - 1; gy += SAMPLE_STEP)
        {
            for (int gx = 1; gx < WIDTH - 1; gx += SAMPLE_STEP)
            {
                int id = m_data[gy][gx];
                if (id != 0 && id != 8) continue;

                TDSSpawnPoint sp;
                sp.position.x = gx * TILE_SIZE + TILE_SIZE / 2.f;
                sp.position.y = gy * TILE_SIZE + TILE_SIZE / 2.f;

                // id 8 = sol intérieur ? Room, id 0 = herbe ? Corridor
                if (id == 8)
                {
                    sp.zone = TDSZoneType::Room;
                }
                else
                {
                    sp.zone = TDSZoneType::Corridor;
                    sp.patrolPoints = BuildPatrolWaypoints(gx, gy);
                }

                m_spawnPoints.push_back(sp);
            }
        }
    }

}