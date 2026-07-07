#include <iostream>

#include "hexMap.h"
#include "raylib.h"
#include "tools.h"
#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>
#endif
HexMap map(22,20,20.0f,{40,20},BROWN,DARKBROWN);
void UpdateDrawFrame()
{
    map.UpdateHover(GetMousePosition());

    BeginDrawing();
    ClearBackground(HexColor(0x013220));
    map.Draw();
    EndDrawing();
}

int main()
{
    InitWindow(720, 720, "Web Test");

#ifdef PLATFORM_WEB
    emscripten_set_main_loop(UpdateDrawFrame, 60, 1);
#else
    while (!WindowShouldClose())
    {
        UpdateDrawFrame();
    }
#endif

    return 0;
}
