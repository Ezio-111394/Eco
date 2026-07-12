#pragma once

#include <vector>

#include "raylib.h"

class Tile;

enum class AnimalKind
{
    Rabbit,
    Cat,
    Rat,
    Dog,
    Bird
};

class AnimalManager
{
public:
    bool IsOccupied(const Tile& tile) const;
    void Place(const Tile& tile, const Texture2D& sprite, AnimalKind kind);
    void Draw() const;
    int GetDiversity() const;

private:
    struct Instance
    {
        float tileX = 0.0f;
        float tileY = 0.0f;
        Vector2 position{};
        const Texture2D* sprite = nullptr;
        AnimalKind kind = AnimalKind::Rabbit;
    };

    std::vector<Instance> instances;
};
