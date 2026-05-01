#include "TDSMap.h"
#include "Engine.h"
#include "Assets/Texture.h"
#include "Modules/AssetsModule.h"

namespace TopDown {
    void TDSMap::Awake() {
        auto* assets = Engine::GetInstance()->GetModuleManager()->GetModule<AssetsModule>();

        m_grassTex = assets->LoadAsset<Texture>("tile_18.png");
        m_wallTex = assets->LoadAsset<Texture>("tile_111.png");
    }

    void TDSMap::Render(sf::RenderWindow* _window) {
        if (!_window || !m_grassTex || !m_wallTex) return;

        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                int tileID = m_data[y][x];

                Texture* currentTex = (tileID == 1) ? m_wallTex : m_grassTex;

                sf::Sprite tileSprite(currentTex->GetTexture());
                tileSprite.setPosition({ static_cast<float>(x * TILE_SIZE), static_cast<float>(y * TILE_SIZE) });
                _window->draw(tileSprite);
            }
        }
    }

    bool TDSMap::IsWalkable(float x, float y) const {
        int gx = static_cast<int>(x / TILE_SIZE);
        int gy = static_cast<int>(y / TILE_SIZE);

        // hors limites = mur
        if (gx < 0 || gx >= WIDTH || gy < 0 || gy >= HEIGHT) return false;

        // 0 est marchable, 1 est un obstacle
        return m_data[gy][gx] == 0;
    }
}