#include <iostream>

#include "game.h"
#include "raylib.h"

#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>
#endif

void UpdateDrawFrame()
{
    UpdateGame();
    BeginDrawing();
    DrawGame();
    EndDrawing();
}


int main()
{
    InitWindow(720, 720, "Web Test");
    InitGame();

#ifdef PLATFORM_WEB
    emscripten_set_main_loop(UpdateDrawFrame, 60, 1);
#else
    while (!WindowShouldClose())
    {
        UpdateDrawFrame();
    }
#endif
    UnloadGame();
    CloseWindow();
    return 0;
}
