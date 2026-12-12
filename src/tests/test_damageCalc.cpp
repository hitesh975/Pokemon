#include <array>
#include <cassert>

#include "damageCalc.h"

struct TypeMatchup {
    PokemonType attackType;
    PokemonType defenseType;
    double effectiveness;
};

int main() {
    const std::array<TypeMatchup, 18> matchups = {{
        {PokemonType::NORMAL, PokemonType::GHOST, 0.0},
        {PokemonType::FIRE, PokemonType::GRASS, 2.0},
        {PokemonType::WATER, PokemonType::FIRE, 2.0},
        {PokemonType::GRASS, PokemonType::WATER, 2.0},
        {PokemonType::ELECTRIC, PokemonType::FLYING, 2.0},
        {PokemonType::ICE, PokemonType::DRAGON, 2.0},
        {PokemonType::FIGHTING, PokemonType::NORMAL, 2.0},
        {PokemonType::POISON, PokemonType::FAIRY, 2.0},
        {PokemonType::GROUND, PokemonType::ELECTRIC, 2.0},
        {PokemonType::FLYING, PokemonType::GRASS, 2.0},
        {PokemonType::PSYCHIC, PokemonType::POISON, 2.0},
        {PokemonType::BUG, PokemonType::DARK, 2.0},
        {PokemonType::ROCK, PokemonType::FLYING, 2.0},
        {PokemonType::GHOST, PokemonType::PSYCHIC, 2.0},
        {PokemonType::DRAGON, PokemonType::DRAGON, 2.0},
        {PokemonType::DARK, PokemonType::GHOST, 2.0},
        {PokemonType::STEEL, PokemonType::FAIRY, 2.0},
        {PokemonType::FAIRY, PokemonType::DRAGON, 2.0}
    }};

    for (const TypeMatchup& matchup : matchups) {
        Move move{};
        move.type = matchup.attackType;

        Pokemon defender{};
        defender.types = {matchup.defenseType};

        assert(TypeEffectivenessCalculator(move, defender) == matchup.effectiveness);
    }

    Move electricMove{};
    electricMove.type = PokemonType::ELECTRIC;
    Pokemon electricImmuneDefender{};
    electricImmuneDefender.types = {PokemonType::WATER, PokemonType::GROUND};
    assert(TypeEffectivenessCalculator(electricMove, electricImmuneDefender) == 0.0);

    Pokemon dualWeakDefender{};
    dualWeakDefender.types = {PokemonType::WATER, PokemonType::FLYING};
    assert(TypeEffectivenessCalculator(electricMove, dualWeakDefender) == 4.0);

    Move fireMove{};
    fireMove.type = PokemonType::FIRE;
    Pokemon dualResistantDefender{};
    dualResistantDefender.types = {PokemonType::WATER, PokemonType::ROCK};
    assert(TypeEffectivenessCalculator(fireMove, dualResistantDefender) == 0.25);

    Move iceMove{};
    iceMove.type = PokemonType::ICE;
    Pokemon iceDefender{};
    iceDefender.types = {PokemonType::ICE};
    assert(TypeEffectivenessCalculator(iceMove, iceDefender) == 0.5);

    Pokemon fireDefender{};
    fireDefender.types = {PokemonType::FIRE};
    assert(TypeEffectivenessCalculator(iceMove, fireDefender) == 1.0);

    Pokemon untypedDefender{};
    assert(TypeEffectivenessCalculator(fireMove, untypedDefender) == 1.0);

    return 0;
}
