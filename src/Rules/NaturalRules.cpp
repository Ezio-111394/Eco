#include "NaturalRules.hpp"

#include "../Sprite/animal.hpp"
#include "../Sprite/cat.hpp"
#include "../Sprite/rabbit.hpp"
#include "../Sprite/rat.hpp"

namespace
{
bool IsRabbit(const animal& candidate)
{
    return dynamic_cast<const Rabbit*>(&candidate) != nullptr;
}

bool IsRat(const animal& candidate)
{
    return dynamic_cast<const Rat*>(&candidate) != nullptr;
}
}

NaturalRuleResult NaturalRules::EvaluatePair(animal& first, animal& second)
{
    if (&first == &second)
        return {};

    if (auto* cat = dynamic_cast<Cat*>(&first))
    {
        if (auto* rat = dynamic_cast<Rat*>(&second))
        {
            cat->Targeting(rat);
            return {NaturalRuleEvent::CatTargetsRat, cat, rat};
        }
    }

    if (auto* cat = dynamic_cast<Cat*>(&second))
    {
        if (auto* rat = dynamic_cast<Rat*>(&first))
        {
            cat->Targeting(rat);
            return {NaturalRuleEvent::CatTargetsRat, cat, rat};
        }
    }

    if (dynamic_cast<Rabbit*>(&first) != nullptr &&
        dynamic_cast<Rabbit*>(&second) != nullptr)
    {
        return {NaturalRuleEvent::RabbitsReproduce, &first, &second};
    }

    return {};
}

void NaturalRules::AssignNearestTargets(const std::vector<animal*>& animals)
{
    for (animal* current : animals)
    {
        if (current == nullptr)
            continue;

        // Flee is an explicit higher-priority state; automatic ecological
        // targeting must not replace its danger target during the turn.
        if (current->GetState() == AnimalState::Flee)
            continue;

        if (dynamic_cast<Rabbit*>(current) != nullptr)
        {
            current->Targeting(animals, IsRabbit);
        }
        else if (dynamic_cast<Cat*>(current) != nullptr)
        {
            current->Targeting(animals, IsRat);
        }
    }
}
