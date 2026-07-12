#include "animal.hpp"

animal::animal()
{
    
}

void animal::SetLife(int value)
{
    life = value < 0 ? 0 : value;
}

int animal::GetLife() const
{
    return life;
}

void animal::SetSpeed(float value)
{
    speed = value < 0.0f ? 0.0f : value;
}

float animal::GetSpeed() const
{
    return speed;
}

void animal::SetState(AnimalState newState)
{
    if (state == newState)
        return;

    AnimalState oldState = state;
    state = newState;
    OnEnterState(oldState, newState);
}

void animal::Targeting(Vector2 location)
{
    targetKind = TargetKind::Position;
    targetLocation = location;
    targetObject = nullptr;
    SetState(AnimalState::Target);
}

void animal::Targeting(Targetable* object)
{
    if (object == nullptr)
    {
        ClearTarget();
        return;
    }

    targetKind = TargetKind::Object;
    targetObject = object;
    SetState(AnimalState::Target);
}

void animal::Targeting(
    const std::vector<animal*>& candidates,
    TargetFilter filter)
{
    animal* nearest = nullptr;
    float nearestDistance = std::numeric_limits<float>::max();

    for (animal* candidate : candidates)
    {
        if (candidate == nullptr || candidate == this ||
            filter == nullptr || !filter(*candidate))
        {
            continue;
        }

        const Vector2 candidatePosition = candidate->GetPosition();
        const float dx = position.x - candidatePosition.x;
        const float dy = position.y - candidatePosition.y;
        const float distance = dx * dx + dy * dy;

        if (distance < nearestDistance)
        {
            nearestDistance = distance;
            nearest = candidate;
        }
    }

    Targeting(static_cast<Targetable*>(nearest));
}

TargetKind animal::GetTargetKind() const
{
    return targetKind;
}

Targetable* animal::GetTargetObject()
{
    return targetKind == TargetKind::Object ? targetObject : nullptr;
}

const Targetable* animal::GetTargetObject() const
{
    return targetKind == TargetKind::Object ? targetObject : nullptr;
}

std::optional<Vector2> animal::GetTargetLocation() const
{
    switch (targetKind)
    {
    case TargetKind::Position:
        return targetLocation;
    case TargetKind::Object:
        return targetObject != nullptr
            ? std::optional<Vector2>{targetObject->GetTargetPosition()}
            : std::nullopt;
    case TargetKind::None:
        return std::nullopt;
    }

    return std::nullopt;
}

animal* animal::GetTarget()
{
    return dynamic_cast<animal*>(GetTargetObject());
}

const animal* animal::GetTarget() const
{
    return dynamic_cast<const animal*>(GetTargetObject());
}

void animal::ClearTarget()
{
    targetKind = TargetKind::None;
    targetObject = nullptr;
    SetState(AnimalState::Idle);
}

void animal::SetPosition(Vector2 newPosition)
{
    position = newPosition;
}

Vector2 animal::GetPosition() const
{
    return position;
}

Vector2 animal::GetTargetPosition() const
{
    return position;
}

AnimalState animal::GetState() const
{
    return state;
}

void animal::UpdateState(float deltaTime)
{
    switch (state)
    {
    case AnimalState::Idle:
        UpdateIdle(deltaTime);
        break;
    case AnimalState::Target:
        UpdateTarget(deltaTime);
        break;
    case AnimalState::Flee:
        UpdateFlee(deltaTime);
        break;
    }
}

void animal::TakeTurn()
{
    // One call represents one complete turn. Speed is measured in world
    // units per turn, so the turn duration passed to state actions is 1.
    UpdateState(1.0f);
}

void animal::OnEnterState(AnimalState oldState, AnimalState newState)
{
}

void animal::UpdateIdle(float deltaTime)
{
}

void animal::UpdateTarget(float deltaTime)
{
    const std::optional<Vector2> destination = GetTargetLocation();
    if (!destination.has_value())
    {
        ClearTarget();
        return;
    }

    const float dx = destination->x - position.x;
    const float dy = destination->y - position.y;
    const float distance = std::sqrt(dx * dx + dy * dy);

    if (distance <= 0.0001f || speed <= 0.0f)
        return;

    const float step = std::min(speed * deltaTime, distance);
    position.x += dx / distance * step;
    position.y += dy / distance * step;

    if (targetKind == TargetKind::Position && step >= distance)
        ClearTarget();
}

void animal::UpdateFlee(float deltaTime)
{
    const std::optional<Vector2> danger = GetTargetLocation();
    if (!danger.has_value())
    {
        ClearTarget();
        return;
    }

    const float dx = position.x - danger->x;
    const float dy = position.y - danger->y;
    const float distance = std::sqrt(dx * dx + dy * dy);

    if (distance <= 0.0001f || speed <= 0.0f)
        return;

    const float step = speed * deltaTime;
    position.x += dx / distance * step;
    position.y += dy / distance * step;
}
