#pragma once
#include "randomPokemonGenerator.h"
#include "moves.h"


bool getCrit(const Move& move);
int GetRandomDamageModifier();
bool getCrit(const Move& move);
int damageCalculator(Pokemon& attacker, Pokemon& defender, const Move& move, double effectiveness, const bool isCritical);