#include <iostream>
#include "raylib.h"
#include "tools.h"
int main()
{
    InitWindow(720,720,"Eco");
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(HexColor(0xffffff));
        DrawText("Eco",20,20,30,HexColor(0x000000));
        EndDrawing();
    }
    std::cout << "Eco project started\n";
    return 0;
}
