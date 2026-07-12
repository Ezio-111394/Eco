#include "AnimalManager.hpp"

#include <algorithm>
#include <iterator>

#include "../Test/tile.hpp"

bool AnimalManager::IsOccupied(const Tile& tile) const
{
    return std::any_of(instances.begin(), instances.end(),
        [&tile](const Instance& instance)
        {
            return instance.tileX == tile.x && instance.tileY == tile.y;
        });
}

void AnimalManager::Place(
    const Tile& tile,
    const Texture2D& sprite,
    AnimalKind kind)
{
    if (IsOccupied(tile))
        return;

    instances.push_back({tile.x, tile.y, tile.center, &sprite, kind});
}

int AnimalManager::GetDiversity() const
{
    bool present[5]{};
    for (const Instance& instance : instances)
        present[static_cast<int>(instance.kind)] = true;

    return static_cast<int>(std::count(std::begin(present), std::end(present), true));
}

void AnimalManager::Draw() const
{
    for (const Instance& instance : instances)
    {
        if (instance.sprite == nullptr)
            continue;

        DrawTexture(
            *instance.sprite,
            static_cast<int>(instance.position.x - instance.sprite->width * 0.5f),
            static_cast<int>(instance.position.y - instance.sprite->height),
            WHITE);
    }
}
