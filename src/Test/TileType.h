#pragma once

#include <raylib.h>
#include <string>

class TileType
{
public:
    enum class Terrain
    {
        HexBuildings,
        HexObjects,
        HexTerrain
    };

    TileType() = default;

    TileType(
        const std::string& name,
        int height,
        Terrain terrain,
        const std::string& terrainId,
        bool walkable = true,
        float movementCost = 1.0f);

    ~TileType();

    TileType(const TileType&) = delete;
    TileType& operator=(const TileType&) = delete;

    TileType(TileType&& other) noexcept;
    TileType& operator=(TileType&& other) noexcept;

    Terrain GetTerrain() const;
    const std::string& GetTerrainId() const;

private:
    std::string name;
    Terrain terrain = Terrain::HexTerrain;
    std::string terrainId;

    int height = 0;

    bool walkable = true;
    float movementCost = 1.0f;
    Texture2D texture{};
};
