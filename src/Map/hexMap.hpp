#pragma once
#include <vector>

#include "hexTile.h"
#include"raylib.h"

class HexMap
{
public:
    HexMap(int x, int y, float tileRadius, Vector2 startPos,Color even,Color odd);
    void UpdateHover(Vector2 mousePos);
    void Draw(const Texture2D* hoverSprite=nullptr, Rectangle hoverSource = {}) const;

private:
    int x = 0;
    int y = 0;
    int hoveredIndex=-1;
    float tileRadius = 0.0f;
    Vector2 startPos{};
    Color evenColor;
    Color oddColor;
    std::vector<HexTile> tiles;
    void Generate(Color even,Color odd);
    Vector2 HexCenter(int x, int y,bool isEven) const;
};
