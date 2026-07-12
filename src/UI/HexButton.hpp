#pragma once

#include "raylib.h"

void DrawHexButton(
    Rectangle bounds,
    Color fill,
    Color border,
    float borderThickness = 2.0f);

bool CheckHexButton(Rectangle bounds, Vector2 point);
