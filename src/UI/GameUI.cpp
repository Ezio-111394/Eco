#include "GameUI.hpp"
#include "HexButton.hpp"

#include <algorithm>
#include <utility>

namespace
{
constexpr float ToolbarHeight = 94.0f;
constexpr float ItemSize = 62.0f;
constexpr float ItemGap = 10.0f;
}

void GameUI::SetPlacementItems(std::vector<PlacementItem> newItems)
{
    items = std::move(newItems);
    if (selectedIndex >= items.size())
        selectedIndex = 0;
}

std::optional<std::size_t> GameUI::Update()
{
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        return std::nullopt;

    const Vector2 mouse = GetMousePosition();
    for (std::size_t i = 0; i < items.size(); ++i)
    {
        if (CheckHexButton(ItemBounds(i), mouse))
        {
            selectedIndex = i;
            return i;
        }
    }

    return std::nullopt;
}

void GameUI::Draw(int diversity, float stability) const
{
    const Rectangle toolbar = ToolbarBounds();
    DrawRectangleRec(toolbar, Fade(Color{14, 24, 22, 255}, 0.94f));
    DrawLineEx({0.0f, toolbar.y}, {static_cast<float>(GetScreenWidth()), toolbar.y}, 2.0f,
               Color{92, 132, 104, 255});

    for (std::size_t i = 0; i < items.size(); ++i)
    {
        const Rectangle bounds = ItemBounds(i);
        const bool selected = i == selectedIndex;
        DrawHexButton(bounds,
            selected ? Color{80, 125, 82, 255} : Color{36, 55, 48, 255},
            selected ? Color{202, 230, 164, 255} : Color{91, 114, 101, 255},
            selected ? 3.0f : 1.5f);

        const PlacementItem& item = items[i];
        if (item.icon != nullptr)
        {
            const float iconSize = 34.0f;
            const Rectangle source{0.0f, 0.0f,
                static_cast<float>(item.icon->width), static_cast<float>(item.icon->height)};
            const Rectangle destination{
                bounds.x + bounds.width * 0.5f,
                bounds.y + 25.0f,
                iconSize,
                iconSize};
            DrawTexturePro(*item.icon, source, destination,
                {iconSize * 0.5f, iconSize * 0.5f}, 0.0f, WHITE);
        }

        const int textWidth = MeasureText(item.label.c_str(), 13);
        DrawText(item.label.c_str(),
            static_cast<int>(bounds.x + (bounds.width - textWidth) * 0.5f),
            static_cast<int>(bounds.y + 45.0f), 13, RAYWHITE);
    }

    const float clampedStability = std::clamp(stability, 0.0f, 100.0f);
    DrawRectangleRounded({14.0f, 14.0f, 238.0f, 66.0f}, 0.18f, 6,
        Fade(Color{14, 24, 22, 255}, 0.9f));
    DrawText(TextFormat("DIVERSITY  %d", diversity), 28, 26, 20,
        Color{202, 230, 164, 255});
    DrawText(TextFormat("STABILITY  %.0f%%", clampedStability), 28, 52, 18,
        Color{151, 207, 196, 255});
}

bool GameUI::CapturesMouse() const
{
    return CheckCollisionPointRec(GetMousePosition(), ToolbarBounds());
}

std::size_t GameUI::GetSelectedIndex() const
{
    return selectedIndex;
}

Rectangle GameUI::ToolbarBounds() const
{
    return {0.0f, static_cast<float>(GetScreenHeight()) - ToolbarHeight,
            static_cast<float>(GetScreenWidth()), ToolbarHeight};
}

Rectangle GameUI::ItemBounds(std::size_t index) const
{
    const float totalWidth = items.empty()
        ? 0.0f
        : items.size() * ItemSize + (items.size() - 1) * ItemGap;
    const float startX = (GetScreenWidth() - totalWidth) * 0.5f;
    return {startX + index * (ItemSize + ItemGap),
            GetScreenHeight() - ToolbarHeight + 14.0f, ItemSize, ItemSize};
}
