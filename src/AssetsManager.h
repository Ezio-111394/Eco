#pragma once

#include <unordered_map>

#include "raylib.h"

class AssetsManager
{
public:
    enum class SpriteSheetType
    {
        Bird,
        Bunny,
        CatRatDog,
        Plant,
        HexBuildings,
        HexObjects,
        HexTerrain
    };

    struct SpriteSheetTypeHash
    {
        std::size_t operator()(SpriteSheetType type) const noexcept
        {
            return std::hash<int>{}(static_cast<int>(type));
        }
    };

    AssetsManager();
    ~AssetsManager();

    AssetsManager(const AssetsManager&) = delete;
    AssetsManager& operator=(const AssetsManager&) = delete;
    AssetsManager(AssetsManager&&) = delete;
    AssetsManager& operator=(AssetsManager&&) = delete;

    void LoadSpriteSheet();
    void UnloadSpriteSheet();
    Texture2D LoadSprite(const Texture2D& sheet, Rectangle source) const;
    const Texture2D& GetSpriteSheet(SpriteSheetType type) const;

private:
    std::unordered_map<SpriteSheetType, Texture2D, SpriteSheetTypeHash> spriteSheets;
};
