#include "map.hpp"
#include "hextile.hpp"

#include <unordered_map>
#include <algorithm>
#include <random>

#define STB_PERLIN_IMPLEMENTATION
#include "stb_perlin.h"

// ------------------------------------------------------------
// Hash key
// ------------------------------------------------------------

struct TileCoord
{
    int x;
    int y;

    bool operator==(const TileCoord& other) const
    {
        return x == other.x && y == other.y;
    }
};

struct TileCoordHash
{
    size_t operator()(const TileCoord& c) const
    {
        size_t h1 = std::hash<int>{}(c.x);
        size_t h2 = std::hash<int>{}(c.y);

        return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
    }
};

// ------------------------------------------------------------
// Globals
// ------------------------------------------------------------

std::unordered_map<TileCoord, HexTile, TileCoordHash> g_Map;

uint32_t g_WorldSeed = 123456789;

// ------------------------------------------------------------
// Map Generation
// ------------------------------------------------------------

void GenMap()
{
    g_Map.clear();

    constexpr int MAP_WIDTH = 200;
    constexpr int MAP_HEIGHT = 200;

    constexpr float NOISE_SCALE = 0.05f;
    constexpr float HEX_RADIUS = 32.0f;

    for (int y = 0; y < MAP_HEIGHT; y++)
    {
        for (int x = 0; x < MAP_WIDTH; x++)
        {
            float noise = stb_perlin_noise3_seed(
                x * NOISE_SCALE,
                y * NOISE_SCALE,
                0.0f,
                0,
                0,
                0,
                g_WorldSeed);

            float worldX = x * HEX_RADIUS * 1.5f;
            float worldY = y * HEX_RADIUS * 1.73205f;

            if (x & 1)
                worldY += HEX_RADIUS * 0.866025f;

            HexTile tile(
                x,
                y,
                { worldX, worldY },
                HEX_RADIUS
            );

            // Example terrain assignment
            // Replace these with your own tile types.
            if (noise < -0.30f)
                tile.type = WATER;
            else if (noise < 0.10f)
                tile.type = GRASS;
            else if (noise < 0.45f)
                tile.type = FOREST;
            else
                tile.type = MOUNTAIN;

            g_Map.emplace(TileCoord{ x, y }, std::move(tile));
        }
    }
}

// ------------------------------------------------------------

void DrawMap()
{
    for (auto& [coord, tile] : g_Map)
    {
        tile.Draw();
    }
}

// ------------------------------------------------------------

void MapUpdateHover()
{
    for (auto& [coord, tile] : g_Map)
    {
        tile.UpdateHover();
    }
}

void DrawMap(){

}

void MapUpdateHover(){

}