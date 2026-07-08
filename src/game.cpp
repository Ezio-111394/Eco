#include <memory>

#include "game.h"
#include "hexMap.h"
#include "raylib.h"
#include "tools.h"
#include "AssetsManager.h"
#include "Sprite/rabbit.h"

namespace
{
    HexMap map(22, 20, 20.0f, {40, 20}, BROWN, DARKBROWN);
    std::unique_ptr<AssetsManager> assets_manager;
    std::unique_ptr<Rabbit> rabbit;
}

void InitGame()
{
    assets_manager = std::make_unique<AssetsManager>();
    rabbit = std::make_unique<Rabbit>(*assets_manager);
}

void UpdateGame()
{
    map.UpdateHover(GetMousePosition());
}

void DrawGame()
{
    ClearBackground(HexColor(0x013220));
    if (rabbit != nullptr)
    {
    map.Draw(&rabbit->GetSprite(Direction::Right));
    }
    else
    {
        map.Draw();
    }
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
 