#include "bird.hpp"

#include "../AssetsManager.h"

namespace
{
void UnloadTextures(const std::unordered_map<Direction, Texture2D>& textures)
{
    for (const auto& [direction, texture] : textures)
        if (texture.id != 0) UnloadTexture(texture);
}

void UnloadAnimations(const std::unordered_map<Direction, std::vector<Texture2D>>& animations)
{
    for (const auto& [direction, frames] : animations)
        for (const Texture2D& frame : frames)
            if (frame.id != 0) UnloadTexture(frame);
}
}

Bird::Bird(AssetsManager& assetsManager)
{
    const Texture2D& sheet = assetsManager.GetSpriteSheet(AssetsManager::SpriteSheetType::Bird);
    const std::unordered_map<Direction, int> rows{
        {Direction::Right, 0}, {Direction::Down, 1},
        {Direction::Up, 2}, {Direction::Left, 3}
    };

    for (const auto& [direction, row] : rows)
    {
        sprites[direction] = assetsManager.LoadSprite(sheet, {0.0f, 32.0f * row, 32.0f, 32.0f});
        auto& frames = animations[direction];
        for (int column = 0; column < 3; ++column)
            frames.push_back(assetsManager.LoadSprite(sheet, {32.0f * column, 32.0f * row, 32.0f, 32.0f}));
    }
}

Bird::~Bird()
{
    UnloadTextures(sprites);
    UnloadAnimations(animations);
}

const Texture2D& Bird::GetSprite(Direction direction) const
{
    return sprites.at(direction);
}

const std::vector<Texture2D>& Bird::GetAnimation(Direction direction) const
{
    return animations.at(direction);
}
