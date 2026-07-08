#pragma once
#include <array>

#include "raylib.h"

class HexTile
{
public:
    HexTile(
        int q,
        int r,
        Vector2 center,
        float radius,
        Color shapeColor = WHITE,
        Color lineColor = BLACK
    );
    bool ContainsPoint(Vector2 point) const;
    void Draw(bool isHovered=false) const;
    void DrawSprite(const Texture2D& sprite, Rectangle source = {}) const;

private:
    int q, r;
    Vector2 center;
    float radius;
    Color shapeColor = WHITE;
    Color lineColor = BLACK;
    
    std::array<Vector2,6> vertices;
    void GenerateVertices();
};
