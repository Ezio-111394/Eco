#include "hexTile.h"

#include <cmath>

HexTile::HexTile(
    int q,
    int r,
    Vector2 center,
    float radius,
    Color shapeColor,
    Color lineColor) :
    q(q),
    r(r),
    center(center),
    radius(radius),
    shapeColor(shapeColor),
    lineColor(lineColor)
{
    GenerateVertices();
}

void HexTile::GenerateVertices()
{
    for (int i = 0; i < 6; ++i)
    {
        constexpr float rotation = 0.0f;
        float angle = (rotation + i * 60.0f) * PI / 180.0f;

        vertices[i] = {
            center.x + std::cos(angle) * radius,
            center.y + std::sin(angle) * radius
        };
    }
}

bool HexTile::ContainsPoint(Vector2 point) const
{
    bool hasPositive = false;
    bool hasNegative = false;

    for (int i = 0; i < 6; ++i)
    {
        const Vector2& a = vertices[i];
        const Vector2& b = vertices[(i + 1) % 6];

        float cross =
            (b.x - a.x) * (point.y - a.y) -
            (b.y - a.y) * (point.x - a.x);

        if (cross > 0.0f) hasPositive = true;
        if (cross < 0.0f) hasNegative = true;

        if (hasPositive && hasNegative)
            return false;
    }

    return true;
}

void HexTile::Draw(bool isHovered) const
{
    Color hovered = isHovered ? RED : shapeColor;
    DrawPoly(center, 6, radius, 0.0f, hovered);
    DrawPolyLines(center, 6, radius, 0.0f, lineColor);
}

void HexTile::DrawSprite(const Texture2D& sprite, Rectangle source) const
{
    if (source.width == 0.0f || source.height == 0.0f)
    {
        DrawTexture(sprite,
                    static_cast<int>(center.x - sprite.width * 0.5f),
                    static_cast<int>(center.y - sprite.height * 0.5f),
                    WHITE);
        return;
    }

    Rectangle destination{
        center.x - source.width * 0.5f,
        center.y - source.height * 0.5f,
        source.width,
        source.height
    };
    DrawTexturePro(sprite, source, destination, Vector2{0.0f, 0.0f}, 0.0f, WHITE);
}
