#pragma once

#include <raylib.h>
#include <unordered_map>
#include <vector>

#include "animal.hpp"

class AssetsManager;

class Rat : public animal
{
public:
    explicit Rat(AssetsManager& assetsManager);
    ~Rat();

    Rat(const Rat&) = delete;
    Rat& operator=(const Rat&) = delete;

    const Texture2D& GetSprite(Direction direction) const;
    const std::vector<Texture2D>& GetAnimation(Direction direction) const;

private:
    std::unordered_map<Direction, Texture2D> sprites;
    std::unordered_map<Direction, std::vector<Texture2D>> animations;
};
