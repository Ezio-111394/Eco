#include "game.hpp"
#include "raylib.h"
#include "UI/CoverUI.hpp"
#include "UI/PauseUI.hpp"

#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>
#endif

namespace
{
enum class GameScreen
{
    MainMenu,
    Playing,
    Paused,
    Credits
};

GameScreen currentScreen = GameScreen::MainMenu;
CoverUI coverUI;
PauseUI pauseUI;

void ResetGame()
{
    UnloadGame();
    InitGame();
}

void HandleCoverAction(CoverAction action)
{
    switch (action)
    {
    case CoverAction::Start:
        currentScreen = GameScreen::Playing;
        break;
    case CoverAction::Credits:
        currentScreen = GameScreen::Credits;
        break;
    case CoverAction::Back:
        currentScreen = GameScreen::MainMenu;
        break;
    case CoverAction::None:
        break;
    }
}

void HandlePauseAction(PauseAction action)
{
    switch (action)
    {
    case PauseAction::Resume:
        currentScreen = GameScreen::Playing;
        break;
    case PauseAction::Restart:
        ResetGame();
        currentScreen = GameScreen::Playing;
        break;
    case PauseAction::Home:
        ResetGame();
        currentScreen = GameScreen::MainMenu;
        break;
    case PauseAction::None:
        break;
    }
}
}

void UpdateDrawFrame()
{
    switch (currentScreen)
    {
    case GameScreen::MainMenu:
        HandleCoverAction(coverUI.Update(false));
        break;
    case GameScreen::Credits:
        HandleCoverAction(coverUI.Update(true));
        break;
    case GameScreen::Playing:
        if (IsKeyPressed(KEY_ESCAPE))
            currentScreen = GameScreen::Paused;
        else
            UpdateGame();
        break;
    case GameScreen::Paused:
        HandlePauseAction(pauseUI.Update());
        break;
    }

    BeginDrawing();
    switch (currentScreen)
    {
    case GameScreen::MainMenu:
        coverUI.Draw(false, {
            GetCoverTerrainSprite(CoverTerrain::E),
            GetCoverTerrainSprite(CoverTerrain::C),
            GetCoverTerrainSprite(CoverTerrain::O)});
        break;
    case GameScreen::Credits:
        coverUI.Draw(true, {
            GetCoverTerrainSprite(CoverTerrain::E),
            GetCoverTerrainSprite(CoverTerrain::C),
            GetCoverTerrainSprite(CoverTerrain::O)});
        break;
    case GameScreen::Playing:
        DrawGame();
        break;
    case GameScreen::Paused:
        DrawGame();
        pauseUI.Draw();
        break;
    }
    EndDrawing();
}

int main()
{
    TraceLog(LOG_INFO, "Working dir: %s", GetWorkingDirectory());

    InitWindow(720, 720, "Eco");
    SetExitKey(KEY_NULL);
    InitGame();

#ifdef PLATFORM_WEB
    emscripten_set_main_loop(UpdateDrawFrame, 60, 1);
#else
    while (!WindowShouldClose())
        UpdateDrawFrame();
#endif

    UnloadGame();
    CloseWindow();
    return 0;
}
