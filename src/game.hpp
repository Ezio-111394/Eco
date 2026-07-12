#pragma once

#include "raylib.h"

#include <cstdint>

void InitGame(std::uint32_t seed = 12345u);
void UpdateGame();
void DrawGame();
void UnloadGame();

enum class CoverTerrain
{
    E,
    C,
    O
};

const Texture2D* GetCoverTerrainSprite(CoverTerrain terrainType);
std::uint32_t GetGameSeed();
