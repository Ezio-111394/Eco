#pragma once

#include <raylib.h>
#include <unordered_map>
#include <vector>

#include "animal.hpp"

class AssetsManager;

class Bird : public animal
{
public:
    explicit Bird(AssetsManager& assetsManager);
    ~Bird();

    Bird(const Bird&) = delete;
    Bird& operator=(const Bird&) = delete;

    const Texture2D& GetSprite(Direction direction) const;
    const std::vector<Texture2D>& GetAnimation(Direction direction) const;

private:
    std::unordered_map<Direction, Texture2D> sprites;
    std::unordered_map<Direction, std::vector<Texture2D>> animations;
};
