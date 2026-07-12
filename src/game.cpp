#include <memory>
#include <optional>
#include <cstdint>

#include "game.hpp"
#include "raylib.h"
#include "tools.hpp"
#include "AssetsManager.h"
#include "Placement/AnimalManager.hpp"
#include "Placement/AnimalPlacement.hpp"
#include "Placement/PlacementSystem.hpp"
#include "Sprite/bird.hpp"
#include "Sprite/cat.hpp"
#include "Sprite/dog.hpp"
#include "Sprite/rabbit.hpp"
#include "Sprite/rat.hpp"
#include "Sprite/terrain.h"
#include "Test/map.h"
#include "UI/GameUI.hpp"

namespace
{
    std::unique_ptr<Map> map;
    std::unique_ptr<AssetsManager> assets_manager;
    std::unique_ptr<Rabbit> rabbit;
    std::unique_ptr<Cat> cat;
    std::unique_ptr<Rat> rat;
    std::unique_ptr<Dog> dog;
    std::unique_ptr<Bird> bird;
    std::unique_ptr<Terrain> terrain;
    std::unique_ptr<AnimalManager> animalManager;
    std::unique_ptr<PlacementSystem> placementSystem;
    std::unique_ptr<GameUI> gameUI;
    float stability = 100.0f;
    std::uint32_t gameSeed = 12345u;

    void SelectAnimalPlacement(std::size_t index)
    {
        if (!placementSystem || !animalManager)
            return;

        switch (index)
        {
        case 0:
            placementSystem->Select(std::make_unique<AnimalPlacement>(
                *animalManager, rabbit->GetSprite(Direction::Left),
                rabbit->GetAnimation(Direction::Left), AnimalKind::Rabbit));
            break;
        case 1:
            placementSystem->Select(std::make_unique<AnimalPlacement>(
                *animalManager, cat->GetSprite(Direction::Left),
                cat->GetAnimation(Direction::Left), AnimalKind::Cat));
            break;
        case 2:
            placementSystem->Select(std::make_unique<AnimalPlacement>(
                *animalManager, rat->GetSprite(Direction::Left),
                rat->GetAnimation(Direction::Left), AnimalKind::Rat));
            break;
        case 3:
            placementSystem->Select(std::make_unique<AnimalPlacement>(
                *animalManager, dog->GetSprite(Direction::Left),
                dog->GetAnimation(Direction::Left), AnimalKind::Dog));
            break;
        case 4:
            placementSystem->Select(std::make_unique<AnimalPlacement>(
                *animalManager, bird->GetSprite(Direction::Left),
                bird->GetAnimation(Direction::Left), AnimalKind::Bird));
            break;
        default:
            break;
        }
    }
}

void InitGame(std::uint32_t seed)
{
    gameSeed = seed;
    assets_manager = std::make_unique<AssetsManager>();
    terrain = std::make_unique<Terrain>(*assets_manager);
    rabbit = std::make_unique<Rabbit>(*assets_manager);
    cat = std::make_unique<Cat>(*assets_manager);
    rat = std::make_unique<Rat>(*assets_manager);
    dog = std::make_unique<Dog>(*assets_manager);
    bird = std::make_unique<Bird>(*assets_manager);
    animalManager = std::make_unique<AnimalManager>();
    placementSystem = std::make_unique<PlacementSystem>();
    gameUI = std::make_unique<GameUI>();
    gameUI->SetPlacementItems({
        {"Rabbit", &rabbit->GetSprite(Direction::Left)},
        {"Cat", &cat->GetSprite(Direction::Left)},
        {"Rat", &rat->GetSprite(Direction::Left)},
        {"Dog", &dog->GetSprite(Direction::Left)},
        {"Bird", &bird->GetSprite(Direction::Left)}
    });
    SelectAnimalPlacement(0);

    map = std::make_unique<Map>(
        Vector2{12.0f, 20.0f},
        60.0f,
        Vector2{40.0f, 40.0f},
        Vector2{GetScreenWidth() * 0.5f, GetScreenHeight() * 0.5f},
        BROWN,
        DARKBROWN,
        1.0f,
        2.0f,
        gameSeed);
}

void UpdateGame()
{
    const std::optional<std::size_t> selection = gameUI
        ? gameUI->Update()
        : std::nullopt;
    if (selection.has_value())
        SelectAnimalPlacement(*selection);

    if (map) map->UpdateHover(GetMousePosition());
    if (placementSystem)
        placementSystem->Update(
            gameUI && gameUI->CapturesMouse()
                ? nullptr
                : (map ? map->GetTile() : nullptr));
}

void DrawGame()
{
    ClearBackground(HexColor(0x013220));
    if (map && terrain) map->DrawMap(*terrain);

    if (animalManager) animalManager->Draw();
    if (placementSystem)
        placementSystem->DrawPreview(
            gameUI && gameUI->CapturesMouse()
                ? nullptr
                : (map ? map->GetTile() : nullptr));

    if (gameUI)
        gameUI->Draw(animalManager ? animalManager->GetDiversity() : 0, stability);
}

void UnloadGame()
{
    placementSystem.reset();
    gameUI.reset();
    animalManager.reset();
    rabbit.reset();
    cat.reset();
    rat.reset();
    dog.reset();
    bird.reset();
    terrain.reset();
    if (assets_manager != nullptr)
    {
        assets_manager->UnloadSpriteSheet();
        assets_manager.reset();
    }
}

const Texture2D* GetCoverTerrainSprite(CoverTerrain terrainType)
{
    if (!terrain)
        return nullptr;

    switch (terrainType)
    {
    case CoverTerrain::E:
        return &terrain->GetHexTerrainSprite("mars_02.png");
    case CoverTerrain::C:
        return &terrain->GetHexTerrainSprite("sand_02.png");
    case CoverTerrain::O:
        return &terrain->GetHexTerrainSprite("grass_05.png");
    }

    return nullptr;
}

std::uint32_t GetGameSeed()
{
    return gameSeed;
}
