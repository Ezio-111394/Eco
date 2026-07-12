#include "TileType.h"

#include <utility>

TileType::TileType(
    const std::string& name,
    int height,
    Terrain terrain,
    const std::string& terrainId,
    bool walkable,
    float movementCost)
    :
    name(name),
    height(height),
    terrain(terrain),
    terrainId(terrainId),
    walkable(walkable),
    movementCost(movementCost)
{
    // texture = LoadTexture(texturePath.c_str());
}

TileType::~TileType()
{
    if (texture.id != 0)
        UnloadTexture(texture);
}

TileType::TileType(TileType&& other) noexcept
{
    *this = std::move(other);
}

TileType& TileType::operator=(TileType&& other) noexcept
{
    if (this == &other)
        return *this;

    if (texture.id != 0)
        UnloadTexture(texture);

    name = std::move(other.name);
    terrain = other.terrain;
    terrainId = std::move(other.terrainId);
    height = other.height;
    walkable = other.walkable;
    movementCost = other.movementCost;
    texture = other.texture;

    other.texture = Texture2D{};

    return *this;
}

TileType::Terrain TileType::GetTerrain() const
{
    return terrain;
}

const std::string& TileType::GetTerrainId() const
{
    return terrainId;
}
