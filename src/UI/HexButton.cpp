#include "HexButton.hpp"

#include <array>
#include <algorithm>

namespace
{
std::array<Vector2, 6> HexVertices(Rectangle bounds)
{
    std::array<Vector2, 6> vertices{};
    const bool horizontal = bounds.width > bounds.height * 1.25f;

    if (horizontal)
    {
        const float bevel = std::min(bounds.height * 0.5f, bounds.width * 0.18f);
        vertices = {{
            {bounds.x + bevel, bounds.y},
            {bounds.x + bounds.width - bevel, bounds.y},
            {bounds.x + bounds.width, bounds.y + bounds.height * 0.5f},
            {bounds.x + bounds.width - bevel, bounds.y + bounds.height},
            {bounds.x + bevel, bounds.y + bounds.height},
            {bounds.x, bounds.y + bounds.height * 0.5f}
        }};
    }
    else
    {
        const float bevel = std::min(bounds.width * 0.5f, bounds.height * 0.18f);
        vertices = {{
            {bounds.x + bounds.width * 0.5f, bounds.y},
            {bounds.x + bounds.width, bounds.y + bevel},
            {bounds.x + bounds.width, bounds.y + bounds.height - bevel},
            {bounds.x + bounds.width * 0.5f, bounds.y + bounds.height},
            {bounds.x, bounds.y + bounds.height - bevel},
            {bounds.x, bounds.y + bevel}
        }};
    }

    return vertices;
}

void FillHex(Rectangle bounds, Color color)
{
    const auto vertices = HexVertices(bounds);
    DrawTriangleFan(vertices.data(), static_cast<int>(vertices.size()), color);
}
}

void DrawHexButton(
    Rectangle bounds,
    Color fill,
    Color border,
    float borderThickness)
{
    FillHex(bounds, fill);

    const auto vertices = HexVertices(bounds);
    const float thickness = std::max(1.0f, borderThickness);
    for (std::size_t i = 0; i < vertices.size(); ++i)
    {
        const Vector2 start = vertices[i];
        const Vector2 end = vertices[(i + 1) % vertices.size()];
        DrawLineEx(start, end, thickness, border);
    }
}

bool CheckHexButton(Rectangle bounds, Vector2 point)
{
    const auto vertices = HexVertices(bounds);
    return CheckCollisionPointPoly(point, vertices.data(), static_cast<int>(vertices.size()));
}
