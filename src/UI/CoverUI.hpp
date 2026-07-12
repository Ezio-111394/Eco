#pragma once

#include "raylib.h"

#include <cstdint>
#include <string>

enum class CoverAction
{
    None,
    Start,
    Credits,
    Back
};

struct CoverTerrainTiles
{
    const Texture2D* e = nullptr;
    const Texture2D* c = nullptr;
    const Texture2D* o = nullptr;
};

class CoverUI
{
public:
    CoverAction Update(bool showingCredits);
    void Draw(bool showingCredits, CoverTerrainTiles terrainTiles) const;
    std::uint32_t GetSeed() const;

private:
    void DrawLogo(CoverTerrainTiles terrainTiles) const;
    void DrawHexPath(const Vector2* points, int count, const Texture2D* tile) const;
    void DrawTerrainHex(Vector2 center, const Texture2D* tile) const;
    void DrawButton(Rectangle bounds, const char* text, bool hovered) const;

    std::string seedText = "12345";
    bool seedFocused = false;
};
