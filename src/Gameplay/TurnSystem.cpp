#include "TurnSystem.hpp"

#include <algorithm>

#include "../Rules/NaturalRules.hpp"
#include "../Sprite/animal.hpp"

void TurnSystem::AddAnimal(animal& actor)
{
    if (std::find(animals.begin(), animals.end(), &actor) == animals.end())
        animals.push_back(&actor);
}

void TurnSystem::RemoveAnimal(animal& actor)
{
    for (animal* other : animals)
    {
        if (other != nullptr && other->GetTargetObject() == &actor)
            other->ClearTarget();
    }

    std::erase(animals, &actor);
}

void TurnSystem::AdvanceTurn()
{
    NaturalRules::AssignNearestTargets(animals);

    for (animal* actor : animals)
    {
        if (actor != nullptr && actor->GetLife() > 0)
            actor->TakeTurn();
    }

    ++turnNumber;
}

std::uint64_t TurnSystem::GetTurnNumber() const
{
    return turnNumber;
}

const std::vector<animal*>& TurnSystem::GetAnimals() const
{
    return animals;
}
