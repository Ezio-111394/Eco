#include <memory>

#include "game.hpp"
#include "raylib.h"
#include "tools.hpp"
#include "AssetsManager.h"
#include "Placement/AnimalManager.hpp"
#include "Placement/AnimalPlacement.hpp"
#include "Placement/PlacementSystem.hpp"
#include "Sprite/rabbit.hpp"
#include "Sprite/terrain.h"
#include "Test/map.h"

namespace
{
    std::unique_ptr<Map> map;
    std::unique_ptr<AssetsManager> assets_manager;
    std::unique_ptr<Rabbit> rabbit;
    std::unique_ptr<Terrain> terrain;
    std::unique_ptr<AnimalManager> animalManager;
    std::unique_ptr<PlacementSystem> placementSystem;
}

void InitGame()
{
    assets_manager = std::make_unique<AssetsManager>();
    terrain = std::make_unique<Terrain>(*assets_manager);
    rabbit = std::make_unique<Rabbit>(*assets_manager);
    animalManager = std::make_unique<AnimalManager>();
    placementSystem = std::make_unique<PlacementSystem>();
    placementSystem->Select(std::make_unique<AnimalPlacement>(
        *animalManager,
        rabbit->GetSprite(Direction::Left)));

    map = std::make_unique<Map>(
        Vector2{12.0f, 20.0f},
        60.0f,
        Vector2{40.0f, 40.0f},
        Vector2{GetScreenWidth() * 0.5f, GetScreenHeight() * 0.5f},
        BROWN,
        DARKBROWN,
        1.0f,
        2.0f);
}

void UpdateGame()
{
    if (map) map->UpdateHover(GetMousePosition());
    if (placementSystem)
        placementSystem->Update(map ? map->GetTile() : nullptr);
}

void DrawGame()
{
    ClearBackground(HexColor(0x013220));
    if (map && terrain) map->DrawMap(*terrain);

    if (animalManager) animalManager->Draw();
    if (placementSystem)
        placementSystem->DrawPreview(map ? map->GetTile() : nullptr);
}

void UnloadGame()
{
    placementSystem.reset();
    animalManager.reset();
    rabbit.reset();
    terrain.reset();
    if (assets_manager != nullptr)
    {
        assets_manager->UnloadSpriteSheet();
        assets_manager.reset();
    }
}
