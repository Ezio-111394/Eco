#include <algorithm>
#include <cmath>
#include <memory>

#include "game.h"
#include "Map/hexMap.hpp"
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

    // Full sprite size (includes the beveled "side face" below the hex).
    // Not needed for layout anymore -- HexTile falls back to it only if
    // hexFootprint is {0,0} -- but kept here since it documents the asset
    // and is handy if you ever need to reserve extra vertical draw space
    // (e.g. for the last row's bevel spilling past the map bounds).
    [[maybe_unused]] constexpr float TILE_WIDTH  = 65.0f;
    [[maybe_unused]] constexpr float TILE_HEIGHT = 89.0f;

    // The actual hex top footprint (not the full sprite/bevel size) --
    // this is what's used for both grid spacing and texture anchoring.
    // NOTE: these were measured assuming flat-top orientation. Now that
    // the grid is pointy-top, double check these against the art again --
    // width should be the flat-to-flat (left-right) extent and height the
    // point-to-point (top-bottom) extent of the hex shape itself.
    constexpr float HEX_WIDTH  = 65.0f;
    constexpr float HEX_HEIGHT = 56.0f;

    const Vector2 hexFootprint{ HEX_WIDTH, HEX_HEIGHT };

    // Pointy-top / "odd-r" row-offset layout: columns (same row) are
    // spaced by the FULL hex width -- they just sit side by side. Rows are
    // the compressed axis since each row's points interlock into the row
    // above/below it. HEX_HEIGHT * 0.75f is the value for a mathematically
    // PERFECT regular hexagon -- stylized art rarely is one exactly, so if
    // you see thin notches or overlap at the seam between rows, nudge this
    // up/down a pixel at a time until it closes cleanly (same trick as
    // before, just on the other axis now).
    constexpr float HEX_STEP_Y = HEX_HEIGHT * 0.75f;

    const Vector2 tileStep{ HEX_WIDTH, HEX_STEP_Y };

    // Odd rows are shifted right by half a column step, so the map's
    // rightmost extent needs that extra half-step accounted for.
    const float mapWidth =
        (20 - 1) * tileStep.x + HEX_WIDTH + tileStep.x * 0.5f;

    const float mapHeight =
        (20 - 1) * tileStep.y + HEX_HEIGHT;

    const Vector2 mapOrigin{
        (GetScreenWidth() - mapWidth) * 0.5f,
        (GetScreenHeight() - mapHeight) * 0.5f
    };

    map = std::make_unique<HexMap>(
              20,
              20,
              tileRadius,
              tileStep,
              hexFootprint,
              mapOrigin,
              GREEN,
              DARKGREEN);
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