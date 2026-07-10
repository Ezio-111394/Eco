#include "hexMap.hpp"

#include "hexTile.h"

#include "raymath.h"
#include <cmath>
#include <iostream>
inline constexpr float SQRT3 = 1.7320508075688772f;

HexMap::HexMap(
    int x,
    int y,
    float tileRadius,
    Vector2 startPos,
    Color even,
    Color odd) :
    x(x),
    y(y),
    tileRadius(tileRadius),
    startPos(startPos),
    evenColor(even),
    oddColor(odd)
{
    Generate(even, odd);
}

Vector2 HexMap::HexCenter(int x, int y, bool isEven) const
{
    if (isEven)
    {
        return {
            float(startPos.x + tileRadius * x * 1.5),
            float(startPos.y + tileRadius * SQRT3 * y)
        };
    }
    else
    {
        return {
            float(startPos.x + tileRadius * x * 1.5),
            float(startPos.y + tileRadius * SQRT3 * (y + 0.5))
        };
    }
};

void HexMap::Generate(Color even, Color odd)
{
    Color tileColor;
    tiles.clear();
    for (int i = 0; i < x; ++i)
    {
        for (int j = 0; j < y; ++j)
        {
            Vector2 center;
            if (i % 2 == 0)
            {
                center = HexCenter(i, j, true);
                tileColor = even;
            }
            else
            {
                center = HexCenter(i, j, false);
                tileColor = odd;
            }
            tiles.emplace_back(i, j, center, tileRadius, tileColor,BLACK);
        }
    }
}

void HexMap::UpdateHover(Vector2 mousePos)
{
    hoveredIndex = -1;
    for (int i = 0; i < tiles.size(); ++i)
    {
        if (tiles[i].ContainsPoint(mousePos))
        {
            hoveredIndex = i;
            break;
        }
    }
}

void HexMap::Draw(const Texture2D* hoverSprite, Rectangle hoverSource) const
{
    for (int i = 0; i < tiles.size(); ++i)
    {
        bool isHovered = (i == hoveredIndex);
        tiles[i].Draw(isHovered);
    }

    if (hoverSprite != nullptr && hoveredIndex >= 0 && hoveredIndex < static_cast<int>(tiles.size()))
    {
        tiles[hoveredIndex].DrawSprite(*hoverSprite, hoverSource);
    }
}
