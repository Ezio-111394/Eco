#pragma once
#include "raylib.h"

class AssetsManager
{
public:
    AssetsManager();
    void LoadSpriteSheet();
    void UnloadSpriteSheet();
    Texture2D LoadSprite(const Texture2D& sheet, Rectangle source) const;
    const Texture2D& GetBunnySheet() const;

private:
    Texture2D birdSheet{};
    Texture2D bunnySheet{};
    Texture2D catratdogSheet{};
    Texture2D plantSheet{};
    Texture2D terrainSheet{};
};
