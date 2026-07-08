#include "game.h"

#include "hexMap.h"
#include "raylib.h"
#include "tools.h"

namespace
{
    HexMap map(22, 20, 20.0f, {40, 20}, BROWN, DARKBROWN);
}

void UpdateGame()
{
    map.UpdateHover(GetMousePosition());
}

void DrawGame()
{
    ClearBackground(HexColor(0x013220));
    map.Draw();
}
