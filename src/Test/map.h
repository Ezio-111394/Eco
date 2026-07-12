#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <vector>

#include <raylib.h>

#include "TileType.h"
#include "tile.hpp"

class Terrain;

class Map
{
public:
    Map(
        Vector2 unitSize = {10, 10},
        float tileRadius = 32.0f,
        Vector2 mapFootPrint = {0, 0},
        Vector2 centerPosition = {360, 360},
        Color evenColor = LIGHTGRAY,
        Color oddColor = GRAY,
        float buildingWeight = 1.0f,
        float terrainWeight = 1.0f,
        std::uint32_t seed = 0);

    void UpdateHover(Vector2 mousePos);
    const Tile* GetTile() const;
    void DrawMap() const;
    void DrawMap(const Terrain& terrain) const;

private:
    static constexpr int TerrainKindCount = 5;

    void InitTerrainTypes();
    void AddTerrainGroup(int terrainKind, const std::string& name, const std::string& idPrefix, int height, float movementCost);
    void AddSpriteGroup(
        const std::string& name,
        TileType::Terrain terrain,
        const char* terrainPath,
        int height,
        float movementCost);
    std::vector<TileType>& ChooseSpritePool(int terrainKind, float poolNoise);
    void Generate(Color even, Color odd);
    Vector2 HexPos(int q, int r) const;

    Vector2 unitSize{};
    int hoverIndex = -1;
    float tileRadius = 0.0f;
    Vector2 tileGap{};
    Vector2 mapFootPrint{};
    Vector2 pixelSize{};
    Vector2 centerPosition{};
    Vector2 startPosition{};
    Color EvenColor{};
    Color OddColor{};
    float buildingWeight = 0.0f;
    float terrainWeight = 0.0f;
    std::uint32_t seed = 0;
    std::vector<Tile> tiles;
    std::vector<int> drawOrder;
    std::array<std::vector<TileType>, TerrainKindCount> terrainTypes;
    std::array<std::vector<TileType>, TerrainKindCount> buildingTypes;
};
