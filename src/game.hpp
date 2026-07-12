#pragma once

#include "raylib.h"

void InitGame();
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
