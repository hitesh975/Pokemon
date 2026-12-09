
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

double TypeEffectivenessCalculator(
    const Move& move,
    const Pokemon& defender
) {
    // Placeholder for type effectiveness calculation
    return 1.0;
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
