#pragma once

#include "PlacementAction.hpp"
#include "AnimalManager.hpp"
#include "raylib.h"

#include <cstddef>
#include <vector>

class AnimalManager;

class AnimalPlacement final : public PlacementAction
{
public:
    AnimalPlacement(
        AnimalManager& animalManager,
        const Texture2D& sprite,
        const std::vector<Texture2D>& previewFrames,
        AnimalKind kind,
        float secondsPerFrame = 0.12f);

    void Update(float deltaTime) override;
    bool CanPlace(const Tile& tile) const override;
    void DrawPreview(const Tile& tile) const override;
    void Commit(const Tile& tile) override;

private:
    AnimalManager& animalManager;
    const Texture2D& sprite;
    const std::vector<Texture2D>& previewFrames;
    AnimalKind kind;
    float secondsPerFrame = 0.12f;
    float animationTime = 0.0f;
    std::size_t currentFrame = 0;
};
