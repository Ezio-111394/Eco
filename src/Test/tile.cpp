#include "tile.hpp"

#include "../Sprite/terrain.h"

Tile::Tile(float x, float y, Vector2 center, float r, Vector2 footprint, float height, Color shape, Color line, float thick)
{
    this->x = x;
    this->y = y;
    this->center = center;
    this->radius = r;
    this->footPrint = footprint;
    this->height = height;
    this->shapeColor = shape;
    this->lineColor = line;
    this->thickness = thick;
    generateVertices();
}

void Tile::generateVertices()
{
    const float footprintWidth = (footPrint.x > 0.0f) ? footPrint.x : radius * SQRT3;
    const float footprintHeight = (footPrint.y > 0.0f) ? footPrint.y : radius * 2.0f;

    const float scaleX = footprintWidth / (radius * SQRT3);
    const float scaleY = footprintHeight / (radius * 2.0f);

    const float offsetX = SQRT3 * radius * 0.5f;
    const float offsetY = radius * 0.5f;

    const std::array<Vector2, 6> localVertices =
    {
        Vector2{0.0f, -radius},
        Vector2{offsetX, -offsetY},
        Vector2{offsetX, offsetY},
        Vector2{0.0f, radius},
        Vector2{-offsetX, offsetY},
        Vector2{-offsetX, -offsetY}
    };

    for (int i = 0; i < static_cast<int>(vertices.size()); i++)
    {
        vertices[i] =
        {
            center.x + localVertices[i].x * scaleX,
            center.y + localVertices[i].y * scaleY
        };
    }
}

void Tile::setType(const TileType* type)
{
    this->type = type;
}

const TileType* Tile::getType() const
{
    return type;
}

bool Tile::ContainsPoint(Vector2 point) const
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

void Tile::Draw(bool hovered, const Terrain* terrain, bool drawSprite) const
{
    Color fillColor = hovered ? GOLD : shapeColor;

    for (int i = 1; i < 5; ++i)
    {
        DrawTriangle(vertices[0], vertices[i], vertices[i + 1], fillColor);
    }

    if (drawSprite && terrain && type)
    {
        const Texture2D& sprite = terrain->GetSprite(*type);
        const Rectangle source{
            0.0f,
            0.0f,
            static_cast<float>(sprite.width),
            static_cast<float>(sprite.height)
        };
        const Rectangle dest{
            center.x,
            center.y,
            footPrint.x,
            footPrint.y
        };
        const Vector2 origin{
            footPrint.x * 0.5f,
            footPrint.y * 0.5f
        };

        DrawTexturePro(sprite, source, dest, origin, 0.0f, hovered ? GOLD : WHITE);
    }
}
