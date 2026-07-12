#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

#include "raylib.h"

class GameUI
{
public:
    struct PlacementItem
    {
        std::string label;
        const Texture2D* icon = nullptr;
    };

    void SetPlacementItems(std::vector<PlacementItem> items);
    std::optional<std::size_t> Update();
    void Draw(int diversity, float stability) const;

    bool CapturesMouse() const;
    std::size_t GetSelectedIndex() const;

private:
    Rectangle ToolbarBounds() const;
    Rectangle ItemBounds(std::size_t index) const;

    std::vector<PlacementItem> items;
    std::size_t selectedIndex = 0;
};
