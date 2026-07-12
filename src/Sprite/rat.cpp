#include "rat.hpp"

#include "../AssetsManager.h"

Rat::Rat(AssetsManager& assetsManager)
{
    const Texture2D& sheet = assetsManager.GetSpriteSheet(AssetsManager::SpriteSheetType::CatRatDog);
    const std::unordered_map<Direction, int> rows{
        {Direction::Left, 1}, {Direction::Right, 2},
        {Direction::Down, 3}, {Direction::Up, 4}
    };

    for (const auto& [direction, row] : rows)
    {
        sprites[direction] = assetsManager.LoadSprite(sheet, {0.0f, 32.0f * row, 32.0f, 32.0f});
        auto& frames = animations[direction];
        for (int column = 0; column < 3; ++column)
            frames.push_back(assetsManager.LoadSprite(sheet, {32.0f * column, 32.0f * row, 32.0f, 32.0f}));
    }
}

Rat::~Rat()
{
    for (const auto& [direction, texture] : sprites)
        if (texture.id != 0) UnloadTexture(texture);
    for (const auto& [direction, frames] : animations)
        for (const Texture2D& frame : frames)
            if (frame.id != 0) UnloadTexture(frame);
}

const Texture2D& Rat::GetSprite(Direction direction) const { return sprites.at(direction); }
const std::vector<Texture2D>& Rat::GetAnimation(Direction direction) const { return animations.at(direction); }
