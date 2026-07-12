#pragma once

#include <memory>

#include "PlacementAction.hpp"

class Tile;

class PlacementSystem
{
public:
    void Select(std::unique_ptr<PlacementAction> action);
    void Clear();

    void Update(const Tile* hoveredTile);
    void DrawPreview(const Tile* hoveredTile) const;

private:
    std::unique_ptr<PlacementAction> currentAction;
};
