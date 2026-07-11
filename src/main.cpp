#include <iostream>

#include "game.h"
#include "raylib.h"

#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>
#endif

bool in_credits = false;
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
    Rectangle btnBounds = {250, 600, 250+192, 600+64};
    Vector2 mousePoint = GetMousePosition();

    ClearBackground(BLACK);

    if (IsKeyPressed(KEY_SPACE)){
        game_started = true;
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) and CheckCollisionPointRec(mousePoint, btnBounds)){
        in_credits = true;
    }

    BeginDrawing();
        if (in_credits){

            if (IsKeyPressed(KEY_ESCAPE)){
                in_credits = false;
            }

            DrawText("Credits", 110, 100, 40, WHITE);
        } else {
            DrawTexture(LoadTexture("resources/Sprites/Kenney/UIPack/PNG/Green/Default/button_rectangle_depth_gradient.png"), 250, 600, WHITE);
            DrawText("Credits", 270, 610, 40, WHITE);

            DrawText("Push Spacebar to start", 110, 300, 40, WHITE);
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
