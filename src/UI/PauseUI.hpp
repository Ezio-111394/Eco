#pragma once

#include "raylib.h"

#include <cstdint>

enum class PauseAction
{
    None,
    Resume,
    Restart,
    Home
};

class PauseUI
{
public:
    PauseAction Update() const;
    void Draw(std::uint32_t seed) const;

private:
    Rectangle ButtonBounds(int index) const;
    void DrawButton(Rectangle bounds, const char* text, bool hovered) const;
};
