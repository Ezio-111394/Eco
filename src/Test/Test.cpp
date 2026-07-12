#include <raylib.h>

#include "../AssetsManager.h"
#include "../Sprite/terrain.h"
#include "map.h"

int main()
{
    InitWindow(720, 720, "Test");
    SetTargetFPS(60);

    {
        AssetsManager assetsManager;
        Terrain terrain(assetsManager);
        Map map({12, 20}, 60, {40, 40}, {360, 360}, BROWN, DARKBROWN, 1, 2);
        while (!WindowShouldClose())
        {
            map.UpdateHover(GetMousePosition());

            BeginDrawing();
            ClearBackground(DARKGREEN);
            map.DrawMap(terrain);
            EndDrawing();
        }
    }

    CloseWindow();
    return 0;
}
