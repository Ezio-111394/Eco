#include "map.h"

#include "../Map/stb_perlin.h"
#include "../Sprite/terrain.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <regex>
#include <string>

namespace
{
    constexpr float SQRT3 = 1.7320508075688772f;
    constexpr int TerrainKindTotal = 5;

    enum TerrainKind
    {
        Dirt = 0,
        Grass,
        Sand,
        Stone,
        Mars
    };

    std::string TerrainId(const std::string& prefix, int index)
    {
        return prefix + "_" + (index < 10 ? "0" : "") + std::to_string(index) + ".png";
    }

    std::string AttributeString(const std::string& line, const char* name)
    {
        const std::regex pattern(std::string(name) + "=\"([^\"]+)\"");
        std::smatch match;

        if (!std::regex_search(line, match, pattern))
            return {};

        return match[1].str();
    }

    float AttributeFloat(const std::string& line, const char* name)
    {
        const std::regex pattern(std::string(name) + "=\"([^\"]+)\"");
        std::smatch match;

        if (!std::regex_search(line, match, pattern))
            return 0.0f;

        return std::stof(match[1].str());
    }

    int TerrainKindFromXmlX(float x)
    {
        const int column = std::clamp(static_cast<int>(x / 122.0f), 0, TerrainKindTotal - 1);
        switch (column)
        {
        case 0:
            return Dirt;
        case 1:
            return Grass;
        case 2:
            return Sand;
        case 3:
            return Mars;
        case 4:
            return Stone;
        }

        return Dirt;
    }

    Color TerrainKindColor(int terrainKind)
    {
        switch (terrainKind)
        {
        case Dirt:
            return BROWN;
        case Grass:
            return DARKGREEN;
        case Sand:
            return BEIGE;
        case Stone:
            return GRAY;
        case Mars:
            return Color{181, 91, 56, 255};
        }

        return LIGHTGRAY;
    }
}

Map::Map(
    Vector2 unitSize,
    float tileRadius,
    Vector2 mapFootPrint,
    Vector2 centerPosition,
    Color evenColor,
    Color oddColor,
    float buildingWeight,
    float terrainWeight,
    std::uint32_t seed)
    : unitSize(unitSize),
      tileRadius(tileRadius),
      tileGap({
          ((mapFootPrint.x > 0.0f) ? mapFootPrint.x : tileRadius * SQRT3),
          ((mapFootPrint.y > 0.0f) ? mapFootPrint.y : tileRadius * 2.0f) * 0.75f
      }),
      mapFootPrint({
          (mapFootPrint.x > 0.0f) ? mapFootPrint.x : tileRadius * SQRT3,
          (mapFootPrint.y > 0.0f) ? mapFootPrint.y : tileRadius * 2.0f
      }),
      pixelSize({
          (unitSize.x - 1.0f) * tileGap.x + this->mapFootPrint.x + ((unitSize.y > 1.0f) ? tileGap.x * 0.5f : 0.0f),
          (unitSize.y - 1.0f) * tileGap.y + this->mapFootPrint.y
      }),
      centerPosition(centerPosition),
      startPosition({
          centerPosition.x - pixelSize.x * 0.5f + this->mapFootPrint.x * 0.5f,
          centerPosition.y - pixelSize.y * 0.5f + this->mapFootPrint.y * 0.5f
      }),
      EvenColor(evenColor),
      OddColor(oddColor),
      buildingWeight(buildingWeight),
      terrainWeight(terrainWeight),
      seed(seed)
{
    InitTerrainTypes();
    Generate(EvenColor, OddColor);
}

void Map::InitTerrainTypes()
{
    AddTerrainGroup(Dirt, "Dirt", "dirt", 0, 1.0f);
    AddTerrainGroup(Grass, "Grass", "grass", 1, 1.0f);
    AddTerrainGroup(Sand, "Sand", "sand", 2, 1.2f);
    AddTerrainGroup(Stone, "Stone", "stone", 3, 1.5f);
    AddTerrainGroup(Mars, "Mars", "mars", 4, 1.4f);

    AddSpriteGroup(
        "Building",
        TileType::Terrain::HexBuildings,
        "resources/Sprites/Kenney/HexagonPack/Spritesheets/hexagonBuildings_sheet.xml",
        0,
        1.0f);
}

void Map::AddTerrainGroup(int terrainKind, const std::string& name, const std::string& idPrefix, int height, float movementCost)
{
    constexpr int TerrainSpriteCount = 19;

    for (int i = 1; i <= TerrainSpriteCount; ++i)
    {
        terrainTypes[terrainKind].emplace_back(
            name,
            height,
            TileType::Terrain::HexTerrain,
            TerrainId(idPrefix, i),
            true,
            movementCost);
    }
}

void Map::AddSpriteGroup(
    const std::string& name,
    TileType::Terrain terrain,
    const char* terrainPath,
    int height,
    float movementCost)
{
    std::ifstream terrainFile(terrainPath);
    std::string line;

    while (std::getline(terrainFile, line))
    {
        if (line.find("<SubTexture") == std::string::npos)
            continue;

        std::string terrainId = AttributeString(line, "name");
        if (terrainId.empty())
            continue;

        Rectangle source{
            AttributeFloat(line, "x"),
            AttributeFloat(line, "y"),
            AttributeFloat(line, "width"),
            AttributeFloat(line, "height")
        };
        if (source.width <= 0.0f || source.height <= 0.0f)
            continue;

        int terrainKind = TerrainKindFromXmlX(source.x);
        buildingTypes[terrainKind].emplace_back(
            name,
            height,
            terrain,
            terrainId,
            true,
            movementCost);
    }
}

std::vector<TileType>& Map::ChooseSpritePool(int terrainKind, float poolNoise)
{
    const float totalWeight = buildingWeight + terrainWeight;
    if (totalWeight <= 0.0f)
        return terrainTypes[terrainKind];

    const float buildingRatio = buildingWeight / totalWeight;
    if (poolNoise < buildingRatio && !buildingTypes[terrainKind].empty())
        return buildingTypes[terrainKind];

    return terrainTypes[terrainKind];
}

void Map::UpdateHover(Vector2 mousePos)
{
    hoverIndex = -1;

    for (auto it = drawOrder.rbegin(); it != drawOrder.rend(); ++it)
    {
        int idx = *it;
        if (tiles[idx].ContainsPoint(mousePos))
        {
            hoverIndex = idx;
            break;
        }
    }
}

const Tile* Map::GetTile() const
{
    if (hoverIndex < 0 || hoverIndex >= static_cast<int>(tiles.size()))
        return nullptr;

    return &tiles[hoverIndex];
}

void Map::DrawMap() const
{
    for (int idx : drawOrder)
    {
        tiles[idx].Draw(idx == hoverIndex);
    }
}

void Map::DrawMap(const Terrain& terrain) const
{
    for (int idx : drawOrder)
    {
        tiles[idx].Draw(idx == hoverIndex, &terrain, true);
    }
}

void Map::Generate(Color even, Color odd)
{
    tiles.clear();

    const int width = static_cast<int>(unitSize.x);
    const int height = static_cast<int>(unitSize.y);
    constexpr float noiseScale = 0.13f;
    const auto seedOffset = [this](std::uint32_t salt)
    {
        std::uint32_t value = seed ^ salt;
        value ^= value >> 16;
        value *= 0x7feb352du;
        value ^= value >> 15;
        value *= 0x846ca68bu;
        value ^= value >> 16;
        return static_cast<float>(value & 0xffffu) / 97.0f;
    };
    const float seedX = seedOffset(0x9e3779b9u);
    const float seedY = seedOffset(0x85ebca6bu);

    for (int q = 0; q < width; q++)
    {
        for (int r = 0; r < height; r++)
        {
            float terrainNoise = stb_perlin_noise3_seed(
                q * noiseScale + seedX,
                r * noiseScale + seedY,
                0.0f,
                0,
                0,
                0,
                static_cast<int>(seed & 0xffu));
            terrainNoise = (terrainNoise + 1.0f) * 0.5f;

            int terrainKind = std::clamp(
                static_cast<int>(terrainNoise * static_cast<float>(terrainTypes.size())),
                0,
                static_cast<int>(terrainTypes.size()) - 1);

            Vector2 center = HexPos(q, r);
            Color tileColor = TerrainKindColor(terrainKind);

            tiles.emplace_back(
                static_cast<float>(q),
                static_cast<float>(r),
                center,
                tileRadius,
                mapFootPrint,
                0.0f,
                tileColor,
                BLACK,
                0.0f);

            float poolNoise = stb_perlin_noise3_seed(
                q * noiseScale + seedX + 71.0f,
                r * noiseScale + seedY + 43.0f,
                0.0f,
                0,
                0,
                0,
                static_cast<int>((seed >> 8) & 0xffu));
            poolNoise = (poolNoise + 1.0f) * 0.5f;

            std::vector<TileType>& spritePool = ChooseSpritePool(terrainKind, poolNoise);
            if (!spritePool.empty())
            {
                float spriteNoise = stb_perlin_noise3_seed(
                    q * noiseScale + seedX + 31.0f,
                    r * noiseScale + seedY + 17.0f,
                    0.0f,
                    0,
                    0,
                    0,
                    static_cast<int>((seed >> 16) & 0xffu));
                spriteNoise = (spriteNoise + 1.0f) * 0.5f;

                int typeIndex = std::clamp(
                    static_cast<int>(spriteNoise * static_cast<float>(spritePool.size())),
                    0,
                    static_cast<int>(spritePool.size()) - 1);
                tiles.back().setType(&spritePool[typeIndex]);
            }
        }
    }

    drawOrder.resize(tiles.size());
    for (int i = 0; i < static_cast<int>(tiles.size()); i++)
        drawOrder[i] = i;

    std::sort(
        drawOrder.begin(),
        drawOrder.end(),
        [this](int a, int b)
        {
            if (tiles[a].center.y != tiles[b].center.y)
                return tiles[a].center.y < tiles[b].center.y;
            return tiles[a].center.x < tiles[b].center.x;
        });
}

Vector2 Map::HexPos(int q, int r) const
{
    return
    {
        startPosition.x + q * tileGap.x + ((r & 1) ? tileGap.x * 0.5f : 0.0f),
        startPosition.y + r * tileGap.y
    };
}
