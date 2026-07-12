#include "SpriteManager.hpp"

SpriteFrame SpriteManager::LocateSprite(const Texture2D& texture, Rectangle source) const
{
    return SpriteFrame{&texture, source};
}
