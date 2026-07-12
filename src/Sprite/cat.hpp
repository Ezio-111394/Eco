#pragma once

#include <raylib.h>
#include <unordered_map>
#include <vector>

#include "animal.hpp"

class AssetsManager;

class Cat : public animal
{
public:
    explicit Cat(AssetsManager& assetsManager);
    ~Cat();

    Cat(const Cat&) = delete;
    Cat& operator=(const Cat&) = delete;

    const Texture2D& GetSprite(Direction direction) const;
    const std::vector<Texture2D>& GetAnimation(Direction direction) const;

private:
    std::unordered_map<Direction, Texture2D> sprites;
    std::unordered_map<Direction, std::vector<Texture2D>> animations;
};
