#pragma once
#include "randomPokemonGenerator.h"
#include "moves.h"

double getStageStats(int baseStat, int stage);
double GetSTAB(const Pokemon& pokemon, const Move& move);

double TypeEffectivenessCalculator(
    const Move& move,
    const Pokemon& defender
);

bool getCrit(const Move& move);
int GetRandomDamageModifier();

int damageCalculator(Pokemon& attacker, Pokemon& defender, Move& move);