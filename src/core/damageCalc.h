#pragma once
#include "randomPokemonGenerator.h"
#include "moves.h"


bool getCrit(const Move& move);
int GetRandomDamageModifier();

int damageCalculator(Pokemon& attacker, Pokemon& defender, Move& move, double effectiveness);