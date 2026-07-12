#include "AssetsManager.h"

AssetsManager::AssetsManager()
{
     LoadSpriteSheet();
}

AssetsManager::~AssetsManager()
{
     UnloadSpriteSheet();
}

void AssetsManager::LoadSpriteSheet()
{
     spriteSheets[SpriteSheetType::Bird] = LoadTexture("resources/bird_1_bluejay.png");
     spriteSheets[SpriteSheetType::Bunny] = LoadTexture("resources/bunnysheet5.png");
     spriteSheets[SpriteSheetType::CatRatDog] = LoadTexture("resources/lpccatratdog_0.png");
     spriteSheets[SpriteSheetType::Plant] = LoadTexture("resources/plant repack_2.png");
     spriteSheets[SpriteSheetType::HexBuildings] = LoadTexture("resources/Sprites/Kenney/HexagonPack/Spritesheets/hexagonBuildings_sheet.png");
     spriteSheets[SpriteSheetType::HexObjects] = LoadTexture("resources/Sprites/Kenney/HexagonPack/Spritesheets/hexagonObjects_sheet.png");
     spriteSheets[SpriteSheetType::HexTerrain] = LoadTexture("resources/Sprites/Kenney/HexagonPack/Spritesheets/hexagonTerrain_sheet.png");
}

void AssetsManager::UnloadSpriteSheet()
{
     for (auto& [type, sheet] : spriteSheets)
     {
          if (sheet.id != 0)
               UnloadTexture(sheet);

          sheet = {};
     }

     spriteSheets.clear();
}

Texture2D AssetsManager::LoadSprite(const Texture2D& sheet, Rectangle source) const
{
     Image sheetImage = LoadImageFromTexture(sheet);
     Image spriteImage = ImageFromImage(sheetImage, source);
     Texture2D sprite = LoadTextureFromImage(spriteImage);

     UnloadImage(spriteImage);
     UnloadImage(sheetImage);

     return sprite;
}

const Texture2D& AssetsManager::GetSpriteSheet(SpriteSheetType type) const
{
     return spriteSheets.at(type);
}
