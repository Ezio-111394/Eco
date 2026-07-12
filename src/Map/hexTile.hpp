#pragma once

#include "raylib.h"

#include <array>

#include "hexTileType.hpp"

class Terrain;

class HexTile
{
public:
    HexTile(
        int q,
        int r,
        Vector2 center,
        float radius,
        // The size of the actual flat hex top face within the sprite, used
        // to anchor the texture correctly when the art has extra height
        // below the hex (e.g. a beveled/isometric "side" face). If left as
        // {0,0}, Draw() falls back to centering on the full texture size.
        Vector2 footprint = Vector2{ 0.0f, 0.0f },
        Color shapeColor = LIGHTGRAY,
        Color lineColor = BLACK);

    void Draw(bool hovered = false, const Terrain* terrain = nullptr) const;

    bool ContainsPoint(Vector2 point) const;

    void SetType(const HexTileType* tileType)
    {
        type = tileType;
    }

    const HexTileType* GetType() const
    {
        return type;
    }

public:
    int q;
    int r;

    Vector2 center;
    float radius;

private:
    void GenerateVertices();

private:
    std::array<Vector2, 6> vertices;

    Vector2 footprint{};

    Color shapeColor;
    Color lineColor;

    const HexTileType* type = nullptr;
};
