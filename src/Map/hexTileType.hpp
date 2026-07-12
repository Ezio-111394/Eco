#pragma once

#include <string>
#include <utility>

class HexTileType
{
public:
    enum class Terrain { HexBuildings, HexObjects, HexTerrain };

    HexTileType() = default;
    HexTileType(std::string name, int height, Terrain terrain,
                std::string terrainId, bool walkable = true,
                float movementCost = 1.0f)
        : name(std::move(name)), terrain(terrain), terrainId(std::move(terrainId)),
          height(height), walkable(walkable), movementCost(movementCost) {}

    Terrain GetTerrain() const { return terrain; }
    const std::string& GetTerrainId() const { return terrainId; }
    int GetHeight() const { return height; }
    bool IsWalkable() const { return walkable; }
    float GetMovementCost() const { return movementCost; }

private:
    std::string name;
    Terrain terrain = Terrain::HexTerrain;
    std::string terrainId;
    int height = 0;
    bool walkable = true;
    float movementCost = 1.0f;
};
