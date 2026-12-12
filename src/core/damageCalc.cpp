
#include "damageCalc.h"
#include <algorithm>

bool hasCategory(const Move& move, MoveCategory category) {
    return std::find(move.categories.begin(), move.categories.end(), category)
           != move.categories.end();
}

static std::mt19937 generator(std::random_device{}());

double getStageStats(int baseStat, int stage, bool isCritical, bool isAttacker) {
    stage = std::clamp(stage, -6, 6);

    if (isCritical) {
        if (isAttacker) {
            stage = std::max(0, stage);
        } else {
            stage = std::min(0, stage);
        }
    }

    double multiplier;

    if (stage >= 0) {
        multiplier = (2.0 + stage) / 2.0;
    } else {
        multiplier = 2.0 / (2.0 - stage);
    }

    return baseStat * multiplier;
}

double GetSTAB(const Pokemon& pokemon, const Move& move) {
    if (std::find(pokemon.types.begin(), pokemon.types.end(), move.type)
        != pokemon.types.end()) {
        return 1.5;
    }

    return 1.0;
}

bool getCrit(const Move& move) {
    const int critDenominator =
        move.effect == MoveEffect::HIGH_CRITICAL ? 8 : 24;

    std::uniform_int_distribution<int> distribution(1, critDenominator);

    return distribution(generator) == 1;
}

int GetRandomDamageModifier() {
    std::uniform_int_distribution<int> distribution(85, 100);
    return distribution(generator);
}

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

int damageCalculator(Pokemon& attacker, Pokemon& defender, Move& move) {
    const bool isCritical = getCrit(move);
    const double critMultiplier = isCritical ? 1.5 : 1.0;

    const int level = std::max(1, attacker.level);

    if (hasCategory(move, MoveCategory::PHYSICAL)) {
        double attack = std::max(1.0, getStageStats(
            attacker.calculatedStats.attack,
            attacker.attackStage,
            isCritical,
            true
        ));

        const double defense = std::max(1.0, getStageStats(
            defender.calculatedStats.defense,
            defender.defenseStage,
            isCritical,
            false
        ));

        if (attacker.Status == MoveEffect::BURN) {
            attack *= 0.5;
        }

        const double baseDamage =
            ((2.0 * level / 5.0 + 2.0) * move.power * attack / defense)
            / 50.0 + 2.0;

        const double finalDamage =
            baseDamage * GetSTAB(attacker, move)
            * TypeEffectivenessCalculator(move, defender)
            * critMultiplier
            * GetRandomDamageModifier() / 100.0;

        return static_cast<int>(finalDamage);

    } else if (hasCategory(move, MoveCategory::SPECIAL)) {
        const double spAtt = std::max(1.0, getStageStats(
            attacker.calculatedStats.spAttack,
            attacker.spAttackStage,
            isCritical,
            true
        ));

        const double spDef = std::max(1.0, getStageStats(
            defender.calculatedStats.spDefense,
            defender.spDefenseStage,
            isCritical,
            false
        ));

        const double baseDamage =
            ((2.0 * level / 5.0 + 2.0) * move.power * spAtt / spDef)
            / 50.0 + 2.0;

        const double finalDamage =
            baseDamage * GetSTAB(attacker, move)
            * TypeEffectivenessCalculator(move, defender)
            * critMultiplier
            * GetRandomDamageModifier() / 100.0;

        return static_cast<int>(finalDamage);
    } else {
        return 0;
    }  
}
