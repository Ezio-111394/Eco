#pragma once

#include "hexTileType.hpp"
#include <vector>

#include "hexTile.hpp"
#include "raylib.h"


class HexMap
{
public:
    // tileStep is the exact PIXEL distance between adjacent tile centers,
    // for a pointy-top hex grid with row offset ("odd-r"):
    //   tileStep.x = horizontal distance between adjacent columns (within
    //                the same row parity); odd rows are shifted right by
    //                tileStep.x * 0.5f
    //   tileStep.y = vertical distance between adjacent rows
    // These should match the real tiling stride of your art (often given
    // in a tileset's spacing/tilemap metadata), NOT be derived from
    // tileRadius. tileRadius is used only for hit-testing / the hover
    // outline, and can be tuned independently of how the art actually tiles.
    //
    // hexFootprint is the size of the actual flat hex top face within the
    // sprite (not the full sprite size). Pass Vector2{0,0} if your art has
    // no extra bevel/side-face height and the hex fills the whole texture.
    HexMap(int x, int y, float tileRadius, Vector2 tileStep, Vector2 hexFootprint, Vector2 startPos, Color even, Color odd);
    void UpdateHover(Vector2 mousePos);
    void Draw() const;

    ~HexMap();

private:
    int x = 0;
    int y = 0;
    int hoveredIndex = -1;
    float tileRadius = 0.0f;
    Vector2 tileStep{};
    Vector2 hexFootprint{};
    Vector2 startPos{};
    Color evenColor;
    Color oddColor;
    std::vector<HexTile> tiles;
    // Indices into `tiles`, sorted back-to-front by screen depth. Needed
    // because beveled/isometric art overlaps between rows: whatever is
    // visually "in front" (further down the screen) must be drawn after
    // whatever is behind it, or bevels will draw over the wrong neighbor.
    std::vector<int> drawOrder;
    void Generate(Color even, Color odd);
    Vector2 HexCenter(int q, int r) const;

    std::vector<HexTileType> terrainTypes;
};