#pragma once

#include <vector>
#include "randomPokemonGenerator.h"

enum class EndTurnEffectType {
    LEECH_SEED,
    BIND,
    WHIRLPOOL,
    FIRE_DAMAGE,
    POISON_DAMAGE,
    SANDSTORM_DAMAGE,
    HAIL_DAMAGE,
    LEECH_SEED_ENDED,
    BIND_ENDED,
    WHIRLPOOL_ENDED,
    FIRE_ENDED,
    POISON_ENDED,
    HP_RECOVERY,
};

struct PokemonEndTurnEffect {
    const Pokemon* pokemon;
    EndTurnEffectType type;
    int value = 0;
};

struct EndTurnInfo {
    std::vector<PokemonEndTurnEffect> pokemonEffects;
};