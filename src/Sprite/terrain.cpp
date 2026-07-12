#include "terrain.h"

#include <fstream>
#include <regex>

namespace
{
float AttributeFloat(const std::string& line, const char* name)
{
    const std::regex pattern(std::string(name) + "=\"([^\"]+)\"");
    std::smatch match;

    if (!std::regex_search(line, match, pattern))
        return 0.0f;

    return std::stof(match[1].str());
}

std::string AttributeString(const std::string& line, const char* name)
{
    const std::regex pattern(std::string(name) + "=\"([^\"]+)\"");
    std::smatch match;

    if (!std::regex_search(line, match, pattern))
        return {};

    return match[1].str();
}

}

Terrain::Terrain(AssetsManager& assetsManager)
{
    InitSprites(assetsManager);
}

Terrain::~Terrain()
{
    UnloadSpriteMap(transformedSprites);
    UnloadSpriteMap(hexBuildingSprites);
    UnloadSpriteMap(hexObjectSprites);
    UnloadSpriteMap(hexTerrainSprites);
}

const Texture2D& Terrain::GetHexBuildingSprite(const std::string& name) const
{
    return hexBuildingSprites.at(name);
}

const Texture2D& Terrain::GetHexObjectSprite(const std::string& name) const
{
    return hexObjectSprites.at(name);
}

const Texture2D& Terrain::GetHexTerrainSprite(const std::string& name) const
{
    return hexTerrainSprites.at(name);
}

const Texture2D& Terrain::GetSprite(const TileType& type, SpriteTransform transform) const
{
    const Texture2D* sprite = nullptr;

    switch (type.GetTerrain())
    {
    case TileType::Terrain::HexBuildings:
        sprite = &GetHexBuildingSprite(type.GetTerrainId());
        break;
    case TileType::Terrain::HexObjects:
        sprite = &GetHexObjectSprite(type.GetTerrainId());
        break;
    case TileType::Terrain::HexTerrain:
        sprite = &GetHexTerrainSprite(type.GetTerrainId());
        break;
    }

    if (!sprite)
        sprite = &GetHexTerrainSprite(type.GetTerrainId());

    if (transform == SpriteTransform::None)
        return *sprite;

    return GetTransformedSprite(*sprite, type, transform);
}

const Texture2D& Terrain::GetSprite(const HexTileType& type) const
{
    switch (type.GetTerrain())
    {
    case HexTileType::Terrain::HexBuildings: return GetHexBuildingSprite(type.GetTerrainId());
    case HexTileType::Terrain::HexObjects: return GetHexObjectSprite(type.GetTerrainId());
    case HexTileType::Terrain::HexTerrain: return GetHexTerrainSprite(type.GetTerrainId());
    }
    return GetHexTerrainSprite(type.GetTerrainId());
}

void Terrain::InitSprites(AssetsManager& assetsManager)
{
    InitHexTerrainSprites(
        assetsManager,
        AssetsManager::SpriteSheetType::HexBuildings,
        "resources/Sprites/Kenney/HexagonPack/Spritesheets/hexagonBuildings_sheet.xml",
        hexBuildingSprites);

    InitHexTerrainSprites(
        assetsManager,
        AssetsManager::SpriteSheetType::HexObjects,
        "resources/Sprites/Kenney/HexagonPack/Spritesheets/hexagonObjects_sheet.xml",
        hexObjectSprites);

    InitHexTerrainSprites(
        assetsManager,
        AssetsManager::SpriteSheetType::HexTerrain,
        "resources/Sprites/Kenney/HexagonPack/Spritesheets/hexagonTerrain_sheet.xml",
        hexTerrainSprites);
}

void Terrain::InitHexTerrainSprites(
    AssetsManager& assetsManager,
    AssetsManager::SpriteSheetType sheetType,
    const char* terrainPath,
    std::unordered_map<std::string, Texture2D>& sprites)
{
    const Texture2D& sheet = assetsManager.GetSpriteSheet(sheetType);
    std::ifstream terrain(terrainPath);
    std::string line;

    while (std::getline(terrain, line))
    {
        if (line.find("<SubTexture") == std::string::npos)
            continue;

        std::string name = AttributeString(line, "name");
        Rectangle source{
            AttributeFloat(line, "x"),
            AttributeFloat(line, "y"),
            AttributeFloat(line, "width"),
            AttributeFloat(line, "height")
        };

        if (!name.empty() && source.width > 0.0f && source.height > 0.0f)
            sprites.emplace(name, assetsManager.LoadSprite(sheet, source));
    }
}

const Texture2D& Terrain::GetTransformedSprite(
    const Texture2D& sprite,
    const TileType& type,
    SpriteTransform transform) const
{
    const std::string key = TransformKey(type, transform);
    auto it = transformedSprites.find(key);
    if (it != transformedSprites.end())
        return it->second;

    auto [newIt, inserted] = transformedSprites.emplace(key, TransformSprite(sprite, transform));
    return newIt->second;
}

Texture2D Terrain::TransformSprite(const Texture2D& sprite, SpriteTransform transform) const
{
    Image image = LoadImageFromTexture(sprite);
    ImageRotate(&image, TransformDegrees(transform));
    Texture2D transformedSprite = LoadTextureFromImage(image);

    UnloadImage(image);

    return transformedSprite;
}

int Terrain::TransformDegrees(SpriteTransform transform) const
{
    switch (transform)
    {
    case SpriteTransform::Rotate60:
        return 60;
    case SpriteTransform::Rotate90:
        return 90;
    case SpriteTransform::Rotate180:
        return 180;
    case SpriteTransform::Rotate270:
        return 270;
    case SpriteTransform::None:
        return 0;
    }

    return 0;
}

std::string Terrain::TransformKey(const TileType& type, SpriteTransform transform) const
{
    return
        std::to_string(static_cast<int>(type.GetTerrain())) + ":" +
        type.GetTerrainId() + ":" +
        std::to_string(static_cast<int>(transform));
}

void Terrain::UnloadSpriteMap(std::unordered_map<std::string, Texture2D>& sprites)
{
    for (auto& [name, sprite] : sprites)
    {
        if (sprite.id != 0)
            UnloadTexture(sprite);

        sprite = {};
    }

    sprites.clear();
}
