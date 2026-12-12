#pragma once

// Individual Pokemon
#include <string>
#include "stats.h"
#include <vector>
#include "pokemons.h"
#include "../data/gameDataBase.h"
#include <random>
using namespace std;

struct PokemonMove {
    std::string moveID;
    int currentPP;
};

struct Pokemon {
    string speciesID;
    string nickname;
    vector<PokemonType> types;

    int level;
    int experience;
    int friendship;

    Nature nature;

    Stats ivs;
    Stats evs;
    Stats calculatedStats;
    int currentHP;

    MoveEffect Status = MoveEffect::NONE;
    std::vector<VolatileStatus> volatileStatuses;
    int confusionTurnsRemaining = 0;
    int sleepTurns = 0;

    int attackStage = 0;
    int defenseStage = 0;
    int spAttackStage = 0;
    int spDefenseStage = 0;
    int speedStage = 0;

    vector<PokemonMove> learnedMoves;
};

class pokemonGenerator {
    public:
        pokemonGenerator(const GameDataBase& database);
        Pokemon generateRandomPokemon(
        const std::vector<const PokemonSpecies*>& pokemonList);

    private:
        const GameDataBase& database;
        std::mt19937 randomEngine;

        Stats generateIVs();
        Nature generateNature();
        int generateLevel();


        std::vector<PokemonMove> generateLearnedMoves(
        const PokemonSpecies& species,
        int level
        );

        const Stats& getBaseStats(const std::string& speciesID) const;

        Stats calculateStats(const Stats& baseStats, const Stats& ivs, const Stats& evs, int level, Nature nature);

};

