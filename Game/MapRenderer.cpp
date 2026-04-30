#include "MapRenderer.h"
#include "MapData.h"
#include "Engine.h"
#include "Assets/Texture.h"
#include "Modules/AssetsModule.h"

namespace TowerDefense2 {
    void MapRenderer::Awake() {
        auto* mm = Engine::GetInstance()->GetModuleManager();
        auto* assets = mm->GetModule<AssetsModule>();

        m_grassTex = assets->LoadAsset<Texture>("towerDefense_tile222.png");
        m_pathTex = assets->LoadAsset<Texture>("towerDefense_tile241.png");
        m_baseTex = assets->LoadAsset<Texture>("scifiStructure_04.png");
    }

    void MapRenderer::Render(sf::RenderWindow* _window) {
        if (!_window || !m_grassTex) return;

        for (int y = 0; y < MapData::HEIGHT; y++) {
            for (int x = 0; x < MapData::WIDTH; x++) {
                int tileID = MapData::level1[y][x];
                Texture* currentTex = m_grassTex;

                if (tileID == 1) currentTex = m_pathTex;
                else if (tileID == 2) currentTex = m_baseTex;

                if (currentTex) {
                    sf::Sprite tileSprite(currentTex->GetTexture());

                    tileSprite.setPosition({
                        static_cast<float>(x * MapData::TILE_SIZE),
                        static_cast<float>(y * MapData::TILE_SIZE)
                        });

                    _window->draw(tileSprite);
                }
            }
        }
    }
}