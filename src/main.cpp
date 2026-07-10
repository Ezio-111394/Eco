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
    TraceLog(LOG_INFO, "Working dir: %s", GetWorkingDirectory());

    InitWindow(1080, 920, "Web Test");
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
