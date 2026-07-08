#include "AssetsManager.h"

AssetsManager::AssetsManager()
{
     LoadSpriteSheet();
}

void AssetsManager::LoadSpriteSheet()
{
     birdSheet = LoadTexture("resources/bird_1_bluejay.png");
     bunnySheet = LoadTexture("resources/bunnysheet5.png");
     catratdogSheet = LoadTexture("resources/lpccatratdog_0.png");
     plantSheet = LoadTexture("resources/plant repack_2.png");
     terrainSheet = LoadTexture("resources/terrain.png");
}

void AssetsManager::UnloadSpriteSheet()
{
     if (birdSheet.id != 0) UnloadTexture(birdSheet);
     if (bunnySheet.id != 0) UnloadTexture(bunnySheet);
     if (catratdogSheet.id != 0) UnloadTexture(catratdogSheet);
     if (plantSheet.id != 0) UnloadTexture(plantSheet);
     if (terrainSheet.id != 0) UnloadTexture(terrainSheet);

     birdSheet = {};
     bunnySheet = {};
     catratdogSheet = {};
     plantSheet = {};
     terrainSheet = {};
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

const Texture2D& AssetsManager::GetBunnySheet() const
{
     return bunnySheet;
}



