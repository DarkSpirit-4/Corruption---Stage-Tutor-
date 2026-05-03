#pragma once
#include "Core/Component.h"
#include <SFML/Graphics.hpp>
#include <vector>

class Texture;

namespace TopDown {

    enum class TDSZoneType
    {
        Room,
        Corridor
    };

    struct TDSSpawnPoint
    {
        Maths::Vector2f position;
        TDSZoneType     zone;
        std::vector<Maths::Vector2f> patrolPoints;
    };

    class TDSMap : public Component {
    public:
        void Awake()  override;
        void Render(sf::RenderWindow* _window) override;

        bool IsWalkable(float x, float y) const;

        bool IsInsideRoom(float worldX, float worldY) const;

        bool IsWater(float x, float y) const;
        bool IsSolid(float x, float y) const;

        const std::vector<TDSSpawnPoint>& GetSpawnPoints() const { return m_spawnPoints; }

        static constexpr float TILE_SIZE = 64.0f;
        static constexpr int   WIDTH = 30;
        static constexpr int   HEIGHT = 30;

    private:
        Texture* m_grassTex = nullptr;  // id 0
        Texture* m_wallTex = nullptr;   // id 1
        Texture* m_wall2Tex = nullptr;  // id 2
        Texture* m_wall3Tex = nullptr;  // id 3
        Texture* m_wall4Tex = nullptr;  // id 4
        Texture* m_wall5Tex = nullptr;  // id 5
        Texture* m_wall6Tex = nullptr;  // id 6
        Texture* m_waterTex = nullptr;  // id 9
        Texture* m_floorTex = nullptr;  // id 8

        int m_data[HEIGHT][WIDTH] = {
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,3,8,1,1,1,1,1,1,4,0,0,0,0,0,3,1,1,8,1,1,4,0,0,0,0},
    {0,0,0,0,0,2,8,8,2,8,8,8,8,2,0,0,0,0,0,2,8,8,8,8,8,2,0,0,0,0},
    {0,0,0,0,0,2,8,8,2,8,8,8,8,2,0,0,0,0,0,2,8,8,8,8,8,2,0,0,0,0},
    {0,0,0,0,0,2,8,8,8,8,8,8,8,5,1,1,1,1,1,6,8,8,8,8,8,8,0,0,0,0},
    {0,0,0,0,0,2,8,8,2,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,2,0,0,0,0},
    {0,0,0,0,0,5,1,1,1,1,1,1,1,1,4,8,8,3,1,4,8,8,8,8,8,2,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,8,8,2,0,5,1,1,1,1,1,6,0,0,0,0},
    {0,0,0,0,0,3,1,1,1,1,4,0,0,0,2,8,8,2,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,2,8,8,8,8,2,0,0,0,2,8,8,2,0,0,0,0,3,1,1,4,0,0,0,0},
    {0,0,0,0,0,8,8,8,8,8,5,1,1,1,6,8,8,5,1,1,1,1,6,8,8,2,0,0,0,0},
    {0,0,0,0,0,2,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,0,0,0,0},
    {0,0,0,0,0,2,8,8,8,8,3,1,1,1,4,8,8,3,1,1,1,1,4,8,8,2,0,0,0,0},
    {0,0,0,0,0,5,1,1,1,1,6,0,0,0,2,8,8,2,0,0,0,0,5,1,1,6,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,8,8,2,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,3,1,1,1,0,0,6,8,8,5,1,1,1,1,1,4,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,2,8,8,8,8,8,8,8,8,8,8,8,8,8,8,2,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,2,8,8,8,8,8,8,8,8,8,8,8,8,8,8,2,0,0,0,0,0,0},
    {0,0,0,0,0,3,1,1,6,8,8,3,1,1,1,4,8,8,8,8,8,8,8,2,0,0,0,0,0,0},
    {0,0,0,0,0,2,8,8,8,8,8,2,0,0,0,2,8,8,8,8,8,8,8,2,0,0,0,0,0,0},
    {0,0,0,0,0,2,8,8,8,8,8,2,0,0,0,5,1,1,1,1,8,8,1,6,0,0,0,0,0,0},
    {0,0,0,0,0,2,8,8,8,8,8,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,5,1,1,8,1,1,6,0,0,0,0,0,0,3,1,8,8,1,4,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,8,8,8,8,2,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,3,1,8,8,1,1,1,1,1,1,6,8,8,8,8,2,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,2,8,8,8,8,8,8,8,8,8,8,8,8,8,8,2,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,2,8,8,8,8,3,1,1,1,1,1,1,1,1,1,6,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,5,1,1,1,1,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
        };

        std::vector<TDSSpawnPoint> m_spawnPoints;

        void BuildSpawnPoints();

        bool IsEnclosedArea(int gx, int gy, int roomSizeThreshold = 30) const;

        std::vector<Maths::Vector2f> BuildPatrolWaypoints(int gx, int gy) const;
    };

}