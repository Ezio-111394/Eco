#include "rabbit.hpp"
#include "../AssetsManager.h"

Rabbit::Rabbit(AssetsManager& assets_manager)
{
    initSprites(assets_manager);
    initAnimations(assets_manager);
}

Rabbit::~Rabbit()
{
    for (const auto& [direction, sprite] : sprites)
    {
        if (sprite.id != 0)
        {
            UnloadTexture(sprite);
        }
    }
    for (const auto& up : runUp)
    {
        if (up.id != 0)
        {
            UnloadTexture(up);
        }
    }
    for (const auto& down : runDown)
    {
        if (down.id != 0)
        {
            UnloadTexture(down);
        }
    }
    for (const auto& left : runLeft)
    {
        if (left.id != 0)
        {
            UnloadTexture(left);
        }
    }
    for (const auto& right : runRight)
    {
        if (right.id != 0)
        {
            UnloadTexture(right);
        }
    }
}
void Rabbit::initSprites(AssetsManager& assets_manager)
{
    const Texture2D& bunnySheet = assets_manager.GetSpriteSheet(AssetsManager::SpriteSheetType::Bunny);
    sprites[Direction::Left] = assets_manager.LoadSprite(bunnySheet, Rectangle{175.0f, 290.0f, 30.0f, 30.0f});
    sprites[Direction::Right] = assets_manager.LoadSprite(bunnySheet, Rectangle{175.0f, 210.0f, 30.0f, 30.0f});
    sprites[Direction::Up] = assets_manager.LoadSprite(bunnySheet, Rectangle{170.0f, 130.0f, 30.0f, 30.0f});
    sprites[Direction::Down] = assets_manager.LoadSprite(bunnySheet, Rectangle{175.0f, 50.0f, 30.0f, 30.0f});
}

const Texture2D& Rabbit::GetSprite(Direction direction) const
{
    return sprites.at(direction);
}

void Rabbit::initAnimations(AssetsManager& assets_manager)
{
    const Texture2D& bunnySheet = assets_manager.GetSpriteSheet(AssetsManager::SpriteSheetType::Bunny);
    for (int i = 0; i < 8; ++i)
    {
        runLeft.push_back(assets_manager.LoadSprite(bunnySheet, Rectangle{40.0f * i, 0.0f, 40.0f, 40.0f}));
        runRight.push_back(assets_manager.LoadSprite(bunnySheet, Rectangle{40.0f * i, 80.0f, 40.0f, 40.0f}));
        runUp.push_back(assets_manager.LoadSprite(bunnySheet, Rectangle{40.0f * i, 160.0f, 40.0f, 40.0f}));
        runDown.push_back(assets_manager.LoadSprite(bunnySheet, Rectangle{40.0f * i, 240.0f, 40.0f, 40.0f}));
    }
}
