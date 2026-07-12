#pragma once

class Tile;

class PlacementAction
{
public:
    virtual ~PlacementAction() = default;

    virtual void Update(float deltaTime) {}
    virtual bool CanPlace(const Tile& tile) const = 0;
    virtual void DrawPreview(const Tile& tile) const = 0;
    virtual void Commit(const Tile& tile) = 0;
};
