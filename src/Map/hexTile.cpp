#include "hexTile.hpp"

#include <cmath>
#include "../Sprite/terrain.h"

// raylib's DrawPoly/DrawPolyLines place vertex 0 at the BOTTOM when
// rotation = 0 (it parametrizes with sin for x / cos for y). Our own
// GenerateVertices() below is a pointy-top hexagon (vertex 0 at angle 30°,
// so vertices land at top/bottom rather than left/right). Passing this
// rotation makes raylib's internally-generated hexagon line up
// vertex-for-vertex with ours, so the untextured fallback fill and the
// hover outline match the actual hit-test polygon (and the pointy-top
// artwork) instead of being rotated relative to it.
inline constexpr float POINTY_TOP_ROTATION_DEG = 60.0f;

HexTile::HexTile(
    int q,
    int r,
    Vector2 center,
    float radius,
    Vector2 footprint,
    Color shapeColor,
    Color lineColor)
    : q(q),
      r(r),
      center(center),
      radius(radius),
      footprint(footprint),
      shapeColor(shapeColor),
      lineColor(lineColor)
{
    GenerateVertices();
}

void HexTile::GenerateVertices()
{
    for (int i = 0; i < 6; i++)
    {
        // +30 degrees puts vertices at the top/bottom (pointy-top) instead
        // of left/right (flat-top).
        float angle = (60.0f * i + 30.0f) * DEG2RAD;

        vertices[i] =
        {
            center.x + cosf(angle) * radius,
            center.y + sinf(angle) * radius
        };
    }
}

bool HexTile::ContainsPoint(Vector2 point) const
{
    bool hasPositive = false;
    bool hasNegative = false;

    for (int i = 0; i < 6; i++)
    {
        const Vector2& a = vertices[i];
        const Vector2& b = vertices[(i + 1) % 6];

        float cross =
            (b.x - a.x) * (point.y - a.y) -
            (b.y - a.y) * (point.x - a.x);

        if (cross > 0.0f)
            hasPositive = true;

        if (cross < 0.0f)
            hasNegative = true;

        if (hasPositive && hasNegative)
            return false;
    }

    return true;
}

void HexTile::Draw(bool hovered, const Terrain* terrain) const
{
    if (type && terrain)
    {
        // Anchor using the true hex footprint, not the full texture size.
        // Beveled/isometric tile art is often taller than the actual hex
        // (extra height for a "side face" below it), so the hex's visual
        // center sits above the image's geometric center. Centering on
        // the full texture would shift every tile upward by half that
        // bevel height. footprint.x/y == 0 means "no footprint supplied,
        // assume the hex fills the texture" for plain (non-beveled) art.
        const Texture2D& sprite = terrain->GetSprite(*type);
        const float footW = footprint.x > 0.0f ? footprint.x : static_cast<float>(sprite.width);
        const float footH = footprint.y > 0.0f ? footprint.y : static_cast<float>(sprite.height);
        DrawTexturePro(sprite,
            {0.0f, 0.0f, static_cast<float>(sprite.width), static_cast<float>(sprite.height)},
            {center.x, center.y, footW, footH}, {footW * 0.5f, footH * 0.5f},
            0.0f, hovered ? GOLD : WHITE);

        if (hovered)
            DrawPolyLines(center, 6, radius, POINTY_TOP_ROTATION_DEG, RED);

        return;
    }

    DrawPoly(center, 6, radius, POINTY_TOP_ROTATION_DEG, hovered ? RED : shapeColor);
}
