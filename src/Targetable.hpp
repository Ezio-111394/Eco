#pragma once

#include "raylib.h"

// Any world object that can be followed or interacted with can implement this
// interface. Its position is queried dynamically while it is being targeted.
class Targetable
{
public:
    virtual ~Targetable() = default;
    virtual Vector2 GetTargetPosition() const = 0;
};
