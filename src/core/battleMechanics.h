#pragma once

#include "../data/gameDataBase.h"
#include "randomPokemonGenerator.h"
#include <vector>

enum class TurnOrder {
    FIRST_POKEMON,
    SECOND_POKEMON
};

class TextBasedBattle {
public:
    TextBasedBattle();
    void startBattle();

    TurnOrder determineTurnOrder(
        const Pokemon& p1,
        const Pokemon& p2,
        const Move& m1,
        const Move& m2
    ) const;

    int calculatePhysicalDamage(
        const Pokemon& attacker,
        const Pokemon& defender,
        const Move& move
    ) const;

    int calculateSpecialDamage(
        const Pokemon& attacker,
        const Pokemon& defender,
        const Move& move
    ) const;

    int MoveResolver(
        Pokemon& attacker,
        Pokemon& defender,
        const Move& move
    ) const;

    double GetSTAB(const Pokemon& pokemon, const Move& move) const;

    double TypeEffectivenessCalculator(
        const Move& move,
        const Pokemon& defender
    ) const;

    double getCrit(const Move& move) const;
    int GetRandomDamageModifier() const;
    void HandleStatusEffects(const Move& move, Pokemon& pokemon, bool which);
    void HandleVolatileStatusEffects(const Move& move, Pokemon& pokemon);

    bool Pokemon1CanAttack = true;
    bool Pokemon2CanAttack = true;
    string StatusMessage = "someething is absolutely wrong (error 001)";
    string SecondaryStatusMessage = "someething is absolutely wrong (error 002)";
    std::vector<string> BattleLog;

private:
    GameDataBase database;
    std::vector<const PokemonSpecies*> PokemonList;
    Pokemon pokemon1;
    Pokemon pokemon2;
};