#include "AnimalPlacement.hpp"

#include "AnimalManager.hpp"
#include "../Test/tile.hpp"

AnimalPlacement::AnimalPlacement(
    AnimalManager& animalManager,
    const Texture2D& sprite,
    const std::vector<Texture2D>& previewFrames,
    AnimalKind kind,
    float secondsPerFrame)
    : animalManager(animalManager),
      sprite(sprite),
      previewFrames(previewFrames),
      kind(kind),
      secondsPerFrame(secondsPerFrame > 0.0f ? secondsPerFrame : 0.12f)
{
}

void AnimalPlacement::Update(float deltaTime)
{
    if (previewFrames.empty())
        return;

    animationTime += deltaTime;
    while (animationTime >= secondsPerFrame)
    {
        animationTime -= secondsPerFrame;
        currentFrame = (currentFrame + 1) % previewFrames.size();
    }
}

bool AnimalPlacement::CanPlace(const Tile& tile) const
{
    return !animalManager.IsOccupied(tile);
}

void AnimalPlacement::DrawPreview(const Tile& tile) const
{
    const Color tint = CanPlace(tile)
        ? Fade(WHITE, 0.55f)
        : Fade(RED, 0.55f);

    const Texture2D& previewSprite = previewFrames.empty()
        ? sprite
        : previewFrames[currentFrame];

    DrawTexture(
        previewSprite,
        static_cast<int>(tile.center.x - previewSprite.width * 0.5f),
        static_cast<int>(tile.center.y - previewSprite.height),
        tint);
}

void AnimalPlacement::Commit(const Tile& tile)
{
    animalManager.Place(tile, sprite, kind);
}
