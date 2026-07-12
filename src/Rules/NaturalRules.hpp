#pragma once

#include <vector>

class animal;

enum class NaturalRuleEvent
{
    None,
    CatTargetsRat,
    RabbitsReproduce
};

struct NaturalRuleResult
{
    NaturalRuleEvent event = NaturalRuleEvent::None;
    animal* actor = nullptr;
    animal* target = nullptr;
};

class NaturalRules
{
public:
    // Evaluates an unordered pair. Cat/rat pairs immediately make the cat
    // target the rat. A pair of distinct rabbits emits a reproduction event;
    // the world/animal manager can then choose a valid tile for the offspring.
    static NaturalRuleResult EvaluatePair(animal& first, animal& second);

    // Assigns targets from world positions. Rabbits seek the nearest other
    // rabbit, while cats seek the nearest rat. Animals without a valid target
    // return to Idle.
    static void AssignNearestTargets(const std::vector<animal*>& animals);
};
