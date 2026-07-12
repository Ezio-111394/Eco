#pragma once

#include <cstddef>
#include <string>
#include <unordered_map>

#include "raylib.h"
#include "../AssetsManager.h"
#include "../Test/TileType.h"
#include "../Map/hexTileType.hpp"

class Terrain
{
public:
    enum class SpriteTransform
    {
        None,
        Rotate60,
        Rotate90,
        Rotate180,
        Rotate270
    };

    explicit Terrain(AssetsManager& assetsManager);
    ~Terrain();

    const Texture2D& GetHexBuildingSprite(const std::string& name) const;
    const Texture2D& GetHexObjectSprite(const std::string& name) const;
    const Texture2D& GetHexTerrainSprite(const std::string& name) const;
    const Texture2D& GetSprite(const TileType& type, SpriteTransform transform = SpriteTransform::None) const;
    const Texture2D& GetSprite(const HexTileType& type) const;

private:
    void InitSprites(AssetsManager& assetsManager);
    void InitHexTerrainSprites(
        AssetsManager& assetsManager,
        AssetsManager::SpriteSheetType sheetType,
        const char* terrainPath,
        std::unordered_map<std::string, Texture2D>& sprites);

    const Texture2D& GetTransformedSprite(
        const Texture2D& sprite,
        const TileType& type,
        SpriteTransform transform) const;
    Texture2D TransformSprite(const Texture2D& sprite, SpriteTransform transform) const;
    int TransformDegrees(SpriteTransform transform) const;
    std::string TransformKey(const TileType& type, SpriteTransform transform) const;
    void UnloadSpriteMap(std::unordered_map<std::string, Texture2D>& sprites);

    std::unordered_map<std::string, Texture2D> hexBuildingSprites;
    std::unordered_map<std::string, Texture2D> hexObjectSprites;
    std::unordered_map<std::string, Texture2D> hexTerrainSprites;
    mutable std::unordered_map<std::string, Texture2D> transformedSprites;
};
