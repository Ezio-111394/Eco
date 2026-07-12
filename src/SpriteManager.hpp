#pragma once

#include "raylib.h"

struct SpriteFrame
{
    const Texture2D* texture = nullptr;
    Rectangle source{};
};

class SpriteManager
{
public:
    SpriteFrame LocateSprite(const Texture2D& texture, Rectangle source) const;
};
