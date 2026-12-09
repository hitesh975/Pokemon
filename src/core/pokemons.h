#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include "stats.h"
#include "moves.h"

// Species information
struct PokemonSpecies {
    std::string id;
    std::string name;
    std::string nickname;
    std::vector<PokemonType> types;

    Stats baseStats;
    std::vector<LearnableMove> learnableMoves;
};

std::unordered_map<std::string, PokemonSpecies> loadPokemonSpeciesFromJson();
