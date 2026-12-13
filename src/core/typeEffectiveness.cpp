#include "typeEffectiveness.h"


static double getSingleTypeEffectiveness(
    PokemonType attackType,
    PokemonType defenseType
) {
    switch (attackType) {
        case PokemonType::NORMAL:
            if (defenseType == PokemonType::GHOST) return 0.0;
            if (defenseType == PokemonType::ROCK ||
                defenseType == PokemonType::STEEL) return 0.5;
            break;
        case PokemonType::FIRE:
            if (defenseType == PokemonType::GRASS ||
                defenseType == PokemonType::ICE ||
                defenseType == PokemonType::BUG ||
                defenseType == PokemonType::STEEL) return 2.0;
            if (defenseType == PokemonType::FIRE ||
                defenseType == PokemonType::WATER ||
                defenseType == PokemonType::ROCK ||
                defenseType == PokemonType::DRAGON) return 0.5;
            break;
        case PokemonType::WATER:
            if (defenseType == PokemonType::FIRE ||
                defenseType == PokemonType::GROUND ||
                defenseType == PokemonType::ROCK) return 2.0;
            if (defenseType == PokemonType::WATER ||
                defenseType == PokemonType::GRASS ||
                defenseType == PokemonType::DRAGON) return 0.5;
            break;
        case PokemonType::GRASS:
            if (defenseType == PokemonType::WATER ||
                defenseType == PokemonType::GROUND ||
                defenseType == PokemonType::ROCK) return 2.0;
            if (defenseType == PokemonType::FIRE ||
                defenseType == PokemonType::GRASS ||
                defenseType == PokemonType::POISON ||
                defenseType == PokemonType::FLYING ||
                defenseType == PokemonType::BUG ||
                defenseType == PokemonType::DRAGON ||
                defenseType == PokemonType::STEEL) return 0.5;
            break;
        case PokemonType::ELECTRIC:
            if (defenseType == PokemonType::WATER ||
                defenseType == PokemonType::FLYING) return 2.0;
            if (defenseType == PokemonType::ELECTRIC ||
                defenseType == PokemonType::GRASS ||
                defenseType == PokemonType::DRAGON) return 0.5;
            if (defenseType == PokemonType::GROUND) return 0.0;
            break;
        case PokemonType::ICE:
            if (defenseType == PokemonType::GRASS ||
                defenseType == PokemonType::GROUND ||
                defenseType == PokemonType::FLYING ||
                defenseType == PokemonType::DRAGON) return 2.0;
            if (defenseType == PokemonType::ICE) return 0.5;
            break;
        case PokemonType::FIGHTING:
            if (defenseType == PokemonType::NORMAL ||
                defenseType == PokemonType::ICE ||
                defenseType == PokemonType::ROCK ||
                defenseType == PokemonType::DARK ||
                defenseType == PokemonType::STEEL) return 2.0;
            if (defenseType == PokemonType::POISON ||
                defenseType == PokemonType::FLYING ||
                defenseType == PokemonType::PSYCHIC ||
                defenseType == PokemonType::BUG ||
                defenseType == PokemonType::FAIRY) return 0.5;
            if (defenseType == PokemonType::GHOST) return 0.0;
            break;
        case PokemonType::POISON:
            if (defenseType == PokemonType::GRASS ||
                defenseType == PokemonType::FAIRY) return 2.0;
            if (defenseType == PokemonType::POISON ||
                defenseType == PokemonType::GROUND ||
                defenseType == PokemonType::ROCK ||
                defenseType == PokemonType::GHOST) return 0.5;
            if (defenseType == PokemonType::STEEL) return 0.0;
            break;
        case PokemonType::GROUND:
            if (defenseType == PokemonType::FIRE ||
                defenseType == PokemonType::ELECTRIC ||
                defenseType == PokemonType::POISON ||
                defenseType == PokemonType::ROCK ||
                defenseType == PokemonType::STEEL) return 2.0;
            if (defenseType == PokemonType::GRASS ||
                defenseType == PokemonType::BUG) return 0.5;
            if (defenseType == PokemonType::FLYING) return 0.0;
            break;
        case PokemonType::FLYING:
            if (defenseType == PokemonType::GRASS ||
                defenseType == PokemonType::FIGHTING ||
                defenseType == PokemonType::BUG) return 2.0;
            if (defenseType == PokemonType::ELECTRIC ||
                defenseType == PokemonType::ROCK ||
                defenseType == PokemonType::STEEL) return 0.5;
            break;
        case PokemonType::PSYCHIC:
            if (defenseType == PokemonType::FIGHTING ||
                defenseType == PokemonType::POISON) return 2.0;
            if (defenseType == PokemonType::PSYCHIC ||
                defenseType == PokemonType::STEEL) return 0.5;
            if (defenseType == PokemonType::DARK) return 0.0;
            break;
        case PokemonType::BUG:
            if (defenseType == PokemonType::GRASS ||
                defenseType == PokemonType::PSYCHIC ||
                defenseType == PokemonType::DARK) return 2.0;
            if (defenseType == PokemonType::FIRE ||
                defenseType == PokemonType::FIGHTING ||
                defenseType == PokemonType::POISON ||
                defenseType == PokemonType::FLYING ||
                defenseType == PokemonType::GHOST ||
                defenseType == PokemonType::STEEL ||
                defenseType == PokemonType::FAIRY) return 0.5;
            break;
        case PokemonType::ROCK:
            if (defenseType == PokemonType::FIRE ||
                defenseType == PokemonType::ICE ||
                defenseType == PokemonType::FLYING ||
                defenseType == PokemonType::BUG) return 2.0;
            if (defenseType == PokemonType::FIGHTING ||
                defenseType == PokemonType::GROUND ||
                defenseType == PokemonType::STEEL) return 0.5;
            break;
        case PokemonType::GHOST:
            if (defenseType == PokemonType::PSYCHIC ||
                defenseType == PokemonType::GHOST) return 2.0;
            if (defenseType == PokemonType::DARK) return 0.5;
            if (defenseType == PokemonType::NORMAL) return 0.0;
            break;
        case PokemonType::DRAGON:
            if (defenseType == PokemonType::DRAGON) return 2.0;
            if (defenseType == PokemonType::STEEL) return 0.5;
            if (defenseType == PokemonType::FAIRY) return 0.0;
            break;
        case PokemonType::DARK:
            if (defenseType == PokemonType::PSYCHIC ||
                defenseType == PokemonType::GHOST) return 2.0;
            if (defenseType == PokemonType::FIGHTING ||
                defenseType == PokemonType::DARK ||
                defenseType == PokemonType::FAIRY) return 0.5;
            break;
        case PokemonType::STEEL:
            if (defenseType == PokemonType::ICE ||
                defenseType == PokemonType::ROCK ||
                defenseType == PokemonType::FAIRY) return 2.0;
            if (defenseType == PokemonType::FIRE ||
                defenseType == PokemonType::WATER ||
                defenseType == PokemonType::ELECTRIC ||
                defenseType == PokemonType::STEEL) return 0.5;
            break;
        case PokemonType::FAIRY:
            if (defenseType == PokemonType::FIGHTING ||
                defenseType == PokemonType::DRAGON ||
                defenseType == PokemonType::DARK) return 2.0;
            if (defenseType == PokemonType::FIRE ||
                defenseType == PokemonType::POISON ||
                defenseType == PokemonType::STEEL) return 0.5;
            break;
    }

    return 1.0;
}

double TypeEffectivenessCalculator(
    const Move& move,
    const Pokemon& defender
) {
    double effectiveness = 1.0;
    for (const PokemonType type : defender.types) {
        effectiveness *= getSingleTypeEffectiveness(move.type, type);
    }

    return effectiveness;
}