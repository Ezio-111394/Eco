#include "PlacementSystem.hpp"

#include "raylib.h"

void PlacementSystem::Select(std::unique_ptr<PlacementAction> action)
{
    currentAction = std::move(action);
}

void PlacementSystem::Clear()
{
    currentAction.reset();
}

void PlacementSystem::Update(const Tile* hoveredTile)
{
    if (currentAction == nullptr || hoveredTile == nullptr)
        return;

    currentAction->Update(GetFrameTime());

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        currentAction->CanPlace(*hoveredTile))
    {
        currentAction->Commit(*hoveredTile);
    }
}

void PlacementSystem::DrawPreview(const Tile* hoveredTile) const
{
    if (currentAction != nullptr && hoveredTile != nullptr)
        currentAction->DrawPreview(*hoveredTile);
}
