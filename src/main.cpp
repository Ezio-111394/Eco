#include <iostream>

#include "game.h"
#include "raylib.h"

#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>
#endif

bool paused = false;
bool game_started = false;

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

void MainMenu(){
    ClearBackground(BLACK);

    if (IsKeyPressed(KEY_SPACE)){
        game_started = true;
    }

    BeginDrawing();
        DrawText("Push Spacebar to start", 110, 300, 40, WHITE);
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
        if (!game_started){
            MainMenu();
        } else {
            UpdateDrawFrame();
        }
    }
#endif
    UnloadGame();
    CloseWindow();
    return 0;
}
