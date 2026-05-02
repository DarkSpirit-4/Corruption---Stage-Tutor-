#pragma once
#include "EnemyT.h"
#include <vector>

namespace TowerDefense2 {

    inline constexpr float SPAWN_INTERVAL = 2.0f;

    inline constexpr float WAVE_PAUSE = 5.0f;

    struct WaveDefinition
    {
        std::vector<EnemyType> enemies;
    };

    inline const std::vector<WaveDefinition> TD2_WAVES =
    {
        // Vague 1 :
        { { EnemyType::SCOUT, EnemyType::SCOUT, EnemyType::SCOUT } },

        // Vague 2 :
        { { EnemyType::SCOUT, EnemyType::SCOUT, EnemyType::SCOUT,
            EnemyType::TANK } },

            // Vague 3 :
            { { EnemyType::SCOUT, EnemyType::SCOUT,
                EnemyType::TANK,
                EnemyType::SCOUT, EnemyType::SCOUT,
                EnemyType::TANK } },

                // Vague 4 :
                { { EnemyType::SCOUT, EnemyType::SCOUT, EnemyType::SCOUT, EnemyType::SCOUT, EnemyType::SCOUT,
                    EnemyType::SCOUT, EnemyType::SCOUT, EnemyType::SCOUT, EnemyType::SCOUT, EnemyType::SCOUT,
                    EnemyType::TANK, EnemyType::TANK, EnemyType::TANK } },

                    // Vague 5 :
                    { { EnemyType::SCOUT, EnemyType::SCOUT, EnemyType::SCOUT, EnemyType::SCOUT, EnemyType::SCOUT,
                        EnemyType::TANK, EnemyType::TANK,
                        EnemyType::PLANE, EnemyType::PLANE } },

                        // Vague 6 :
                        { { EnemyType::SCOUT, EnemyType::SCOUT, EnemyType::SCOUT,
                            EnemyType::TANK, EnemyType::TANK,
                            EnemyType::PLANE,
                            EnemyType::SCOUT, EnemyType::SCOUT, EnemyType::SCOUT,
                            EnemyType::TANK,
                            EnemyType::PLANE } },

                            // Vague 7 :
                            { { EnemyType::TANK, EnemyType::TANK, EnemyType::TANK, EnemyType::TANK, EnemyType::TANK,
                                EnemyType::PLANE, EnemyType::PLANE, EnemyType::PLANE } },

                                // Vague 8 :
                                { { EnemyType::TANK,
                                    EnemyType::SCOUT, EnemyType::SCOUT, EnemyType::SCOUT,
                                    EnemyType::TANK,
                                    EnemyType::PLANE, EnemyType::PLANE,
                                    EnemyType::SCOUT, EnemyType::SCOUT,
                                    EnemyType::TANK, EnemyType::TANK, EnemyType::TANK,
                                    EnemyType::PLANE, EnemyType::PLANE, EnemyType::PLANE } },

                                    // Vague 9 :
                                    { { EnemyType::SCOUT, EnemyType::SCOUT, EnemyType::SCOUT, EnemyType::SCOUT, EnemyType::SCOUT,
                                        EnemyType::TANK, EnemyType::TANK, EnemyType::TANK,
                                        EnemyType::PLANE, EnemyType::PLANE, EnemyType::PLANE,
                                        EnemyType::SCOUT, EnemyType::SCOUT, EnemyType::SCOUT,
                                        EnemyType::TANK,
                                        EnemyType::SCOUT, EnemyType::SCOUT, EnemyType::SCOUT,
                                        EnemyType::PLANE, EnemyType::PLANE } },

                                        // Vague 10 :
                                        { { EnemyType::TANK, EnemyType::TANK, EnemyType::TANK, EnemyType::TANK, EnemyType::TANK,
                                            EnemyType::BOSS,
                                            EnemyType::SCOUT, EnemyType::SCOUT, EnemyType::SCOUT, EnemyType::SCOUT, EnemyType::SCOUT,
                                            EnemyType::SCOUT, EnemyType::SCOUT, EnemyType::SCOUT, EnemyType::SCOUT, EnemyType::SCOUT,
                                            EnemyType::PLANE, EnemyType::PLANE, EnemyType::PLANE, EnemyType::PLANE, EnemyType::PLANE } },
    };

}
