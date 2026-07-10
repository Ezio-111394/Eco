#include "hexMap.hpp"
#include "hexTile.hpp"

#include "raymath.h"
#include "stb_perlin.h"

#include <algorithm>
#include <cmath>

HexMap::HexMap(
    int x,
    int y,
    float tileRadius,
    Vector2 tileStep,
    Vector2 hexFootprint,
    Vector2 startPos,
    Color even,
    Color odd)
    : x(x),
      y(y),
      tileRadius(tileRadius),
      tileStep(tileStep),
      hexFootprint(hexFootprint),
      startPos(startPos),
      evenColor(even),
      oddColor(odd)
{
    // Load terrain types
    terrainTypes.emplace_back(
        "Water",
        0,
        "resources/Sprites/Kenney/HexagonTile/Tiles/tileWater.png",
        false,
        999.0f);

    terrainTypes.emplace_back(
        "Sand",
        1,
        "resources/Sprites/Kenney/HexagonTile/Tiles/tileSand.png");

    terrainTypes.emplace_back(
        "Grass",
        2,
        "resources/Sprites/Kenney/HexagonTile/Tiles/tileGrass.png");

    terrainTypes.emplace_back(
        "Rock",
        3,
        "resources/Sprites/Kenney/HexagonTile/Tiles/tileRock.png");

    terrainTypes.emplace_back(
        "Snow",
        4,
        "resources/Sprites/Kenney/HexagonTile/Tiles/tileSnow.png");

    Generate(even, odd);
}

HexMap::~HexMap() = default;

Vector2 HexMap::HexCenter(int q, int r) const
{
    // Pointy-top hex layout, "odd-r" row offset (redblobgames terminology).
    // Columns (q) are spaced by the full tileStep.x; rows (r) are the
    // compressed axis (tileStep.y is normally ~0.75 * hex height for a
    // pointy-top hex), and odd ROWS are shifted right by half a column
    // step -- the opposite axis pairing from flat-top layouts. tileStep
    // is an exact pixel stride (see hexMap.hpp comment) rather than
    // something derived from tileRadius -- stylized tile art rarely
    // matches a mathematically perfect hexagon's footprint, and even tiny
    // mismatches compound across the grid into a moiré/fan pattern. Using
    // the real pixel stride removes that entirely.
    return
    {
        startPos.x + q * tileStep.x
            + ((r & 1) ? tileStep.x * 0.5f : 0.0f),
        startPos.y + r * tileStep.y
    };
}

void HexMap::Generate(Color even, Color odd)
{
    tiles.clear();

    constexpr float noiseScale = 0.08f;

    for (int i = 0; i < x; i++)
    {
        for (int j = 0; j < y; j++)
        {
            bool evenColumn = (i % 2 == 0);

            Vector2 center = HexCenter(i, j);

            Color tileColor = evenColumn ? even : odd;

            tiles.emplace_back(
                i,
                j,
                center,
                tileRadius,
                hexFootprint,
                tileColor,
                BLACK);

            HexTile& tile = tiles.back();

            float n = stb_perlin_noise3(
                i * noiseScale,
                j * noiseScale,
                0.0f,
                0,
                0,
                0);

            n = (n + 1.0f) * 0.5f;

            int height = std::clamp(
                static_cast<int>(n * terrainTypes.size()),
                0,
                static_cast<int>(terrainTypes.size()) - 1);

            tile.SetType(&terrainTypes[height]);
        }
    }

    // Rebuild the back-to-front draw order. Beveled/isometric art overlaps
    // between rows, so tiles must be drawn in ascending screen-Y order
    // (whatever is visually further "back" drawn first) or a tile's bevel
    // can end up drawn over a neighbor that should be in front of it.
    drawOrder.resize(tiles.size());
    for (int i = 0; i < static_cast<int>(tiles.size()); i++)
        drawOrder[i] = i;

    std::sort(
        drawOrder.begin(),
        drawOrder.end(),
        [this](int a, int b)
        {
            if (tiles[a].center.y != tiles[b].center.y)
                return tiles[a].center.y < tiles[b].center.y;
            return tiles[a].center.x < tiles[b].center.x;
        });
}

void HexMap::UpdateHover(Vector2 mousePos)
{
    hoveredIndex = -1;

    for (int i = 0; i < static_cast<int>(tiles.size()); i++)
    {
        if (tiles[i].ContainsPoint(mousePos))
        {
            hoveredIndex = i;
            break;
        }
    }
}

void HexMap::Draw() const
{
    for (int idx : drawOrder)
    {
        tiles[idx].Draw(idx == hoveredIndex);
    }
}