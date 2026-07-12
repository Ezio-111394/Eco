#include "stb_perlin.h"

#include "hexMap.hpp"
#include "../Sprite/terrain.h"

#include <algorithm>
#include <fstream>
#include <regex>

namespace
{
enum TerrainKind { Dirt, Grass, Sand, Stone, Mars };

std::string TerrainId(const std::string& prefix, int index)
{
    return prefix + "_" + (index < 10 ? "0" : "") + std::to_string(index) + ".png";
}

std::string AttributeString(const std::string& line, const char* name)
{
    const std::regex pattern(std::string(name) + "=\"([^\"]+)\"");
    std::smatch match;
    return std::regex_search(line, match, pattern) ? match[1].str() : std::string{};
}

float AttributeFloat(const std::string& line, const char* name)
{
    const std::string value = AttributeString(line, name);
    return value.empty() ? 0.0f : std::stof(value);
}

int TerrainKindFromXmlX(float x)
{
    switch (std::clamp(static_cast<int>(x / 122.0f), 0, 4))
    {
    case 0: return Dirt;
    case 1: return Grass;
    case 2: return Sand;
    case 3: return Mars;
    default: return Stone;
    }
}

Color TerrainColor(int kind)
{
    constexpr Color mars{181, 91, 56, 255};
    const Color colors[] = {BROWN, DARKGREEN, BEIGE, GRAY, mars};
    return colors[std::clamp(kind, 0, 4)];
}
}

HexMap::HexMap(int x, int y, float tileRadius, Vector2 tileStep,
               Vector2 hexFootprint, Vector2 startPos, Color even, Color odd,
               float buildingWeight, float terrainWeight)
    : x(x), y(y), tileRadius(tileRadius), tileStep(tileStep),
      hexFootprint(hexFootprint), startPos(startPos), evenColor(even),
      oddColor(odd), buildingWeight(buildingWeight), terrainWeight(terrainWeight)
{
    InitTerrainTypes();
    Generate(even, odd);
}

void HexMap::InitTerrainTypes()
{
    AddTerrainGroup(Dirt, "Dirt", "dirt", 0, 1.0f);
    AddTerrainGroup(Grass, "Grass", "grass", 1, 1.0f);
    AddTerrainGroup(Sand, "Sand", "sand", 2, 1.2f);
    AddTerrainGroup(Stone, "Stone", "stone", 3, 1.5f);
    AddTerrainGroup(Mars, "Mars", "mars", 4, 1.4f);
    AddSpriteGroup("Building", HexTileType::Terrain::HexBuildings,
        "resources/Sprites/Kenney/HexagonPack/Spritesheets/hexagonBuildings_sheet.xml", 0, 1.0f);
}

void HexMap::AddTerrainGroup(int kind, const std::string& name,
                             const std::string& prefix, int height, float cost)
{
    for (int i = 1; i <= 19; ++i)
        terrainTypes[kind].emplace_back(name, height,
            HexTileType::Terrain::HexTerrain, TerrainId(prefix, i), true, cost);
}

void HexMap::AddSpriteGroup(const std::string& name, HexTileType::Terrain terrain,
                            const char* xmlPath, int height, float cost)
{
    std::ifstream file(xmlPath);
    std::string line;
    while (std::getline(file, line))
    {
        if (line.find("<SubTexture") == std::string::npos) continue;
        const std::string id = AttributeString(line, "name");
        const float width = AttributeFloat(line, "width");
        const float imageHeight = AttributeFloat(line, "height");
        if (!id.empty() && width > 0.0f && imageHeight > 0.0f)
            buildingTypes[TerrainKindFromXmlX(AttributeFloat(line, "x"))]
                .emplace_back(name, height, terrain, id, true, cost);
    }
}

std::vector<HexTileType>& HexMap::ChooseSpritePool(int kind, float noise)
{
    const float total = buildingWeight + terrainWeight;
    if (total > 0.0f && noise < buildingWeight / total && !buildingTypes[kind].empty())
        return buildingTypes[kind];
    return terrainTypes[kind];
}

Vector2 HexMap::HexCenter(int q, int r) const
{
    return {startPos.x + q * tileStep.x + ((r & 1) ? tileStep.x * 0.5f : 0.0f),
            startPos.y + r * tileStep.y};
}

void HexMap::Generate(Color even, Color odd)
{
    tiles.clear();
    constexpr float scale = 0.13f;
    for (int q = 0; q < x; ++q)
    for (int r = 0; r < y; ++r)
    {
        float terrainNoise = (stb_perlin_noise3(q * scale, r * scale, 0, 0, 0, 0) + 1.0f) * 0.5f;
        const int kind = std::clamp(static_cast<int>(terrainNoise * TerrainKindCount), 0, TerrainKindCount - 1);
        tiles.emplace_back(q, r, HexCenter(q, r), tileRadius, hexFootprint,
                           TerrainColor(kind), BLACK);

        const float poolNoise = (stb_perlin_noise3(q * scale + 71, r * scale + 43, 0, 0, 0, 0) + 1.0f) * 0.5f;
        auto& pool = ChooseSpritePool(kind, poolNoise);
        if (!pool.empty())
        {
            const float spriteNoise = (stb_perlin_noise3(q * scale + 31, r * scale + 17, 0, 0, 0, 0) + 1.0f) * 0.5f;
            const int index = std::clamp(static_cast<int>(spriteNoise * pool.size()), 0, static_cast<int>(pool.size()) - 1);
            tiles.back().SetType(&pool[index]);
        }
    }

    drawOrder.resize(tiles.size());
    for (int i = 0; i < static_cast<int>(tiles.size()); ++i) drawOrder[i] = i;
    std::sort(drawOrder.begin(), drawOrder.end(), [this](int a, int b) {
        return tiles[a].center.y == tiles[b].center.y
            ? tiles[a].center.x < tiles[b].center.x
            : tiles[a].center.y < tiles[b].center.y;
    });
}

void HexMap::UpdateHover(Vector2 mousePos)
{
    hoveredIndex = -1;
    for (auto it = drawOrder.rbegin(); it != drawOrder.rend(); ++it)
        if (tiles[*it].ContainsPoint(mousePos)) { hoveredIndex = *it; break; }
}

const HexTile* HexMap::GetTile() const
{
    return hoveredIndex >= 0 && hoveredIndex < static_cast<int>(tiles.size())
        ? &tiles[hoveredIndex] : nullptr;
}

void HexMap::Draw() const
{
    for (int i : drawOrder) tiles[i].Draw(i == hoveredIndex);
}

void HexMap::Draw(const Terrain& terrain) const
{
    for (int i : drawOrder) tiles[i].Draw(i == hoveredIndex, &terrain);
}
