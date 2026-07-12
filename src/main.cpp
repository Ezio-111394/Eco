#include <iostream>

#include "game.hpp"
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
    TraceLog(LOG_INFO, "Working dir: %s", GetWorkingDirectory());

    InitWindow(720, 720, "Eco");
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
