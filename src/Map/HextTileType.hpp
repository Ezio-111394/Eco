#pragma once

#include "raylib.h"
#include <string>

class HexTileType
{
public:
    HexTileType() = default;

    HexTileType(
        const std::string& name,
        int height,
        const std::string& texturePath,
        bool walkable = true,
        float movementCost = 1.0f)
        : name(name),
          height(height),
          texturePath(texturePath),
          walkable(walkable),
          movementCost(movementCost)
    {
        texture = LoadTexture(texturePath.c_str());
    }

    ~HexTileType()
    {
        if (texture.id != 0)
            UnloadTexture(texture);
    }

    // Non-copyable (Texture2D owns a GPU resource)
    HexTileType(const HexTileType&) = delete;
    HexTileType& operator=(const HexTileType&) = delete;

    // Moveable
    HexTileType(HexTileType&& other) noexcept
    {
        *this = std::move(other);
    }

    HexTileType& operator=(HexTileType&& other) noexcept
    {
        if (this == &other)
            return *this;

        if (texture.id != 0)
            UnloadTexture(texture);

        name = std::move(other.name);
        texturePath = std::move(other.texturePath);
        height = other.height;
        walkable = other.walkable;
        movementCost = other.movementCost;
        texture = other.texture;

        other.texture = Texture2D{};

        return *this;
    }

public:
    std::string name;
    std::string texturePath;

    int height = 0;

    bool walkable = true;
    float movementCost = 1.0f;

    Texture2D texture{};
};