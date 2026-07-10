#include <algorithm>
#include <cmath>
#include <memory>

#include "game.h"
#include "hexMap.hpp"
#include "raylib.h"
#include "tools.h"
#include "AssetsManager.h"
#include "Sprite/rabbit.h"

namespace
{
    std::unique_ptr<HexMap> map;
    std::unique_ptr<AssetsManager> assets_manager;
    std::unique_ptr<Rabbit> rabbit;
}

void InitGame()
{
    assets_manager = std::make_unique<AssetsManager>();
    rabbit = std::make_unique<Rabbit>(*assets_manager);

    const float tileRadius = std::min(GetScreenWidth() * 0.035f, GetScreenHeight() * 0.055f);
    const float mapWidth = 20.0f * tileRadius * 1.5f;
    const float mapHeight = 20.0f * tileRadius * std::sqrt(3.0f);
    const Vector2 mapOrigin = {
        GetScreenWidth() * 0.5f - mapWidth * 0.5f,
        GetScreenHeight() * 0.5f - mapHeight * 0.5f
    };

    map = std::make_unique<HexMap>(20, 20, tileRadius, mapOrigin, GREEN, DARKGREEN);
}

void UpdateGame()
{
}

void DrawGame()
{
    ClearBackground(HexColor(0x013220));
    if (map) map->Draw();
}

void UnloadGame()
{
    rabbit.reset();
    if (assets_manager!=nullptr)
    {
        assets_manager->UnloadSpriteSheet();
        assets_manager.reset();
    }
}
 