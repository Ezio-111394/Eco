#pragma once

#include <array>
#include <cmath>
#include <raylib.h>

#include "TileType.h"


class Terrain;

class Tile
{
public:
    Tile(
        float x = 0,
        float y = 0,
        Vector2 center = {0, 0},
        float r = 0,
        Vector2 footprint = {0, 0},
        float height = 0,
        Color shape = WHITE,
        Color line = BLACK,
        float thick = 0);

    void setType(const TileType* type);
    const TileType* getType() const;
    bool ContainsPoint(Vector2 point) const;
    void Draw(bool hovered = false, const Terrain* terrain = nullptr, bool drawSprite = false) const;

    float x;
    float y;
    Vector2 center;
    float radius;
    Vector2 footPrint;
    float height;
    Color shapeColor;
    Color lineColor;
    float thickness;

private:
    void generateVertices();

    float SQRT3 = sqrt(3);
    std::array<Vector2, 6> vertices;
    const TileType* type = nullptr;
};
