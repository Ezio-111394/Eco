#pragma once

#include "raylib.h"

#include "../Targetable.hpp"

#include <algorithm>
#include <limits>
#include <cmath>
#include <optional>
#include <vector>

enum class AnimalState
{
    Idle,
    Target,
    Flee
};

enum class Direction
{
    Left,
    Right,
    Up,
    Down
};

enum class TargetKind
{
    None,
    Position,
    Object
};

class animal : public Targetable
{
public:
    using TargetFilter = bool (*)(const animal& candidate);

    animal();
    virtual ~animal() = default;
    void SetLife(int value);
    int GetLife() const;
    void SetSpeed(float value);
    float GetSpeed() const;

    void SetState(AnimalState state);
    AnimalState GetState() const;
    void UpdateState(float deltaTime);
    void TakeTurn();

    // A target can be a fixed world position or any moving Targetable object.
    // A null object clears the target and returns the animal to Idle.
    void Targeting(Vector2 location);
    void Targeting(Targetable* object);
    void Targeting(const std::vector<animal*>& candidates, TargetFilter filter);
    TargetKind GetTargetKind() const;
    Targetable* GetTargetObject();
    const Targetable* GetTargetObject() const;
    std::optional<Vector2> GetTargetLocation() const;

    // Compatibility helper: returns a target only when the object is an animal.
    animal* GetTarget();
    const animal* GetTarget() const;
    void ClearTarget();

    void SetPosition(Vector2 newPosition);
    Vector2 GetPosition() const;
    Vector2 GetTargetPosition() const override;

protected:
    virtual void OnEnterState(AnimalState oldState, AnimalState newState);
    virtual void UpdateIdle(float deltaTime);
    virtual void UpdateTarget(float deltaTime);
    virtual void UpdateFlee(float deltaTime);

private:
    AnimalState state = AnimalState::Idle;
    TargetKind targetKind = TargetKind::None;
    Vector2 targetLocation{};
    Targetable* targetObject = nullptr;
    Vector2 position{};
    int life = 100;
    float speed = 1.0f;
};
