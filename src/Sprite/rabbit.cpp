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

const std::vector<Texture2D>& Rabbit::GetAnimation(Direction direction) const
{
    switch (direction)
    {
    case Direction::Left: return runLeft;
    case Direction::Right: return runRight;
    case Direction::Up: return runUp;
    case Direction::Down: return runDown;
    }

    return runLeft;
}

void Rabbit::initAnimations(AssetsManager& assets_manager)
{
    const Texture2D& bunnySheet = assets_manager.GetSpriteSheet(AssetsManager::SpriteSheetType::Bunny);

    // This sheet is tightly packed rather than a uniform 40x40 grid. These
    // rectangles follow the actual non-transparent bounds of the six hopping
    // poses, ordered ground -> air -> ground -> stretch -> air -> ground.
    const std::vector<Rectangle> downFrames{
        {29.0f, 52.0f, 19.0f, 26.0f},
        {62.0f, 15.0f, 19.0f, 28.0f},
        {62.0f, 51.0f, 19.0f, 27.0f},
        {103.0f, 47.0f, 19.0f, 31.0f},
        {138.0f, 19.0f, 21.0f, 23.0f},
        {139.0f, 50.0f, 19.0f, 25.0f}
    };
    const std::vector<Rectangle> upFrames{
        {31.0f, 138.0f, 19.0f, 28.0f},
        {63.0f, 95.0f, 21.0f, 30.0f},
        {64.0f, 136.0f, 19.0f, 31.0f},
        {104.0f, 135.0f, 19.0f, 35.0f},
        {142.0f, 96.0f, 19.0f, 28.0f},
        {143.0f, 140.0f, 19.0f, 27.0f}
    };
    const std::vector<Rectangle> rightFrames{
        {28.0f, 218.0f, 25.0f, 27.0f},
        {59.0f, 181.0f, 26.0f, 26.0f},
        {59.0f, 216.0f, 26.0f, 28.0f},
        {91.0f, 217.0f, 33.0f, 28.0f},
        {135.0f, 179.0f, 29.0f, 25.0f},
        {134.0f, 218.0f, 29.0f, 25.0f}
    };
    const std::vector<Rectangle> leftFrames{
        {27.0f, 289.0f, 25.0f, 27.0f},
        {59.0f, 255.0f, 26.0f, 26.0f},
        {61.0f, 288.0f, 26.0f, 28.0f},
        {96.0f, 288.0f, 33.0f, 28.0f},
        {137.0f, 259.0f, 29.0f, 25.0f},
        {138.0f, 291.0f, 29.0f, 25.0f}
    };

    const auto loadFrames = [&assets_manager, &bunnySheet](
        const std::vector<Rectangle>& sources,
        std::vector<Texture2D>& destination)
    {
        destination.reserve(sources.size());
        for (const Rectangle source : sources)
            destination.push_back(assets_manager.LoadSprite(bunnySheet, source));
    };

    loadFrames(downFrames, runDown);
    loadFrames(upFrames, runUp);
    loadFrames(rightFrames, runRight);
    loadFrames(leftFrames, runLeft);
}
