#pragma once

#include <raylib.h>
#include <unordered_map>
#include <vector>

#include "animal.hpp"

class AssetsManager;

class Rabbit : public animal
{
public:
    explicit Rabbit(AssetsManager& assets_manager);
    ~Rabbit();
    const Texture2D& GetSprite(Direction direction) const;
    const std::vector<Texture2D>& GetAnimation(Direction direction) const;
private:
    void initSprites(AssetsManager& assets_manager);
    void initAnimations(AssetsManager& assets_manager);
    std::unordered_map<Direction,Texture2D> sprites;
    std::vector<Texture2D> runLeft;
    std::vector<Texture2D> runRight;
    std::vector<Texture2D> runUp;
    std::vector<Texture2D> runDown;
};
