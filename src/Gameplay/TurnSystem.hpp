#pragma once

#include <cstdint>
#include <vector>

class animal;

class TurnSystem
{
public:
    void AddAnimal(animal& actor);
    void RemoveAnimal(animal& actor);

    // Applies natural targeting rules, then lets every living animal perform
    // exactly one action according to its current state.
    void AdvanceTurn();

    std::uint64_t GetTurnNumber() const;
    const std::vector<animal*>& GetAnimals() const;

private:
    std::vector<animal*> animals;
    std::uint64_t turnNumber = 0;
};
