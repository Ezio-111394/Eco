#pragma once

#include <array>
#include <string>
#include <vector>

#include "hexTile.hpp"
#include "hexTileType.hpp"
#include "raylib.h"

class Terrain;

class HexMap
{
public:
    HexMap(int x, int y, float tileRadius, Vector2 tileStep,
           Vector2 hexFootprint, Vector2 startPos, Color even, Color odd,
           float buildingWeight = 1.0f, float terrainWeight = 2.0f);

    void UpdateHover(Vector2 mousePos);
    const HexTile* GetTile() const;
    void Draw() const;
    void Draw(const Terrain& terrain) const;

private:
    static constexpr int TerrainKindCount = 5;

    void InitTerrainTypes();
    void AddTerrainGroup(int kind, const std::string& name,
                         const std::string& idPrefix, int height,
                         float movementCost);
    void AddSpriteGroup(const std::string& name, HexTileType::Terrain terrain,
                        const char* xmlPath, int height, float movementCost);
    std::vector<HexTileType>& ChooseSpritePool(int kind, float noise);
    void Generate(Color even, Color odd);
    Vector2 HexCenter(int q, int r) const;

    int x = 0;
    int y = 0;
    int hoveredIndex = -1;
    float tileRadius = 0.0f;
    Vector2 tileStep{};
    Vector2 hexFootprint{};
    Vector2 startPos{};
    Color evenColor{};
    Color oddColor{};
    float buildingWeight = 1.0f;
    float terrainWeight = 2.0f;
    std::vector<HexTile> tiles;
    std::vector<int> drawOrder;
    std::array<std::vector<HexTileType>, TerrainKindCount> terrainTypes;
    std::array<std::vector<HexTileType>, TerrainKindCount> buildingTypes;
};
