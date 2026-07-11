#include <iostream>

#include "game.h"
#include "raylib.h"

#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>
#endif

bool paused = false;

void UpdateDrawFrame()
{
    if (IsKeyPressed(KEY_ESCAPE)){
        std::cout << "Paused";
        paused = !paused;
    }

    if (!paused){
        UpdateGame();
    }

    BeginDrawing();
        DrawGame();

        if (paused){
            DrawText("Paused", 300, 300, 40, WHITE);
        }
    EndDrawing();
}


int main()
{
    TraceLog(LOG_INFO, "Working dir: %s", GetWorkingDirectory());

    InitWindow(720, 720, "Web Test");
    InitGame();

    SetExitKey(KEY_NULL);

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
