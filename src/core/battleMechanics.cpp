#include "battleMechanics.h"
#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <stdexcept>
#include <random>
#include <limits>
#include <chrono>
#include <thread>
#include "moves.h"
using namespace std;



//////////////IMPORTANTTTTT THIS SHIT IS OUTDATED WE AINT USING TS DO NOT CONTRIBUTE ANYTHING HERE////////////////
namespace {
void pauseForUi() {
    cout << "\n" << flush;
    std::this_thread::sleep_for(std::chrono::milliseconds(650));
}

bool hasCategory(const Move& move, MoveCategory category) {
    return std::find(move.categories.begin(), move.categories.end(), category) != move.categories.end();
}

double getStageMultiplier(int stage) {
    if (stage >= 0) {
        return (2.0 + stage) / 2.0;
    }
    return 2.0 / (2.0 - stage);
}

int getEffectiveStat(int baseStat, int stage) {
    return std::max(1, static_cast<int>(baseStat * getStageMultiplier(stage)));
}
}

static std::mt19937 generator(std::random_device{}());

///////////////////   NOTE   /////////////////////

    //NEED TO ADD:
        //damage calc
        //move categories resolver

        // goodluck _||_ im sleeping 


TextBasedBattle::TextBasedBattle() {
    pokemonGenerator generator(database);

    for (const auto& [id, species] : database.getAllPokemons()) {
        (void)id;
        PokemonList.push_back(&species);
    }

    if (PokemonList.empty()) {
        throw runtime_error("Cannot create a battle without Pokemon");
    }

    pokemon1 = generator.generateRandomPokemon(PokemonList);
    pokemon2 = generator.generateRandomPokemon(PokemonList);
}





//determine turn order
TurnOrder determineTurnOrder(
    const Pokemon& p1,
    const Pokemon& p2,
    const Move& m1,
    const Move& m2
) {
    if (m1.priority > m2.priority) {
        return TurnOrder::FIRST_POKEMON;
    } else if (m1.priority < m2.priority) {
        return TurnOrder::SECOND_POKEMON;
      } else {
          int p1Speed = getEffectiveStat(p1.calculatedStats.speed, p1.speedStage);
          int p2Speed = getEffectiveStat(p2.calculatedStats.speed, p2.speedStage);
          if (p1.Status == MoveEffect::PARALYZE) {
              p1Speed = max(1, p1Speed / 4);
          }
          if (p2.Status == MoveEffect::PARALYZE) {
              p2Speed = max(1, p2Speed / 4);
          }
          if (p1Speed > p2Speed) {
              return TurnOrder::FIRST_POKEMON;
          } else if (p1Speed < p2Speed) {
              return TurnOrder::SECOND_POKEMON;
            } else {
              return (rand() % 2 == 0) ? TurnOrder::FIRST_POKEMON : TurnOrder::SECOND_POKEMON;
              }
    }
  }






double TextBasedBattle::getCrit(const Move& move) const {
    const int critDenominator = move.effect == MoveEffect::HIGH_CRITICAL ? 8 : 16;
    std::uniform_int_distribution<int> distribution(1, critDenominator);
    return distribution(generator) == 1 ? 2.0 : 1.0;
}





int TextBasedBattle::GetRandomDamageModifier() const {
    std::uniform_int_distribution<int> distribution(85, 100);
    return distribution(generator);
}




//get STAB
double GetSTAB(const Pokemon& pokemon, const Move& move) {
    if (std::find(pokemon.types.begin(), pokemon.types.end(), move.type) != pokemon.types.end()) {
        return 1.5;
    }
    return 1.0;
}




double TextBasedBattle::GetSTAB(const Pokemon& pokemon, const Move& move) const {
    return ::GetSTAB(pokemon, move);
}






TurnOrder TextBasedBattle::determineTurnOrder(
    const Pokemon& p1,
    const Pokemon& p2,
    const Move& m1,
    const Move& m2
) const {
    return ::determineTurnOrder(p1, p2, m1, m2);
}






//////////IRONNNNNNNNNNNNNNNNNNNN///////////////////////iron iron iron iron iron iron iron iron iron iron iron iron iron iro nrin riorn irneifen
double TextBasedBattle::TypeEffectivenessCalculator(
    const Move& move,
    const Pokemon& defender
) const {
    (void)move;
    (void)defender;
    return 1.0;
}









//calculate physical damage
int TextBasedBattle::calculatePhysicalDamage(
    const Pokemon& attacker,
    const Pokemon& defender,
    const Move& move
) const {
    if (!hasCategory(move, MoveCategory::PHYSICAL) || move.power <= 0) {
        return 0;
    }

    const int level = max(1, attacker.level);
    const int attack = max(1, getEffectiveStat(attacker.calculatedStats.attack, attacker.attackStage));
    const int defense = max(1, getEffectiveStat(defender.calculatedStats.defense, defender.defenseStage));

    const double baseDamage =
        ((2.0 * level / 5.0 + 2.0) * move.power * attack / defense) / 50.0 + 2.0;

    double finalDamage =
        baseDamage * GetSTAB(attacker, move)
        * TypeEffectivenessCalculator(move, defender)
        * getCrit(move)
        * GetRandomDamageModifier() / 100.0;

    if (attacker.Status == MoveEffect::BURN) {
        finalDamage *= 0.5;
    }

    return finalDamage > 0.0
        ? max(1, static_cast<int>(finalDamage))
        : 0;
}








//calculate special damage
int TextBasedBattle::calculateSpecialDamage(
    const Pokemon& attacker,
    const Pokemon& defender,
    const Move& move
) const {
    if (!hasCategory(move, MoveCategory::SPECIAL) || move.power <= 0) {
        return 0;
    }

    const int level = max(1, attacker.level);
    const int attack = max(1, getEffectiveStat(attacker.calculatedStats.spAttack, attacker.spAttackStage));
    const int defense = max(1, getEffectiveStat(defender.calculatedStats.spDefense, defender.spDefenseStage));

    const double baseDamage =
        ((2.0 * level / 5.0 + 2.0) * move.power * attack / defense) / 50.0 + 2.0;

    const double finalDamage =
        baseDamage * GetSTAB(attacker, move)
        * TypeEffectivenessCalculator(move, defender)
        * getCrit(move)
        * GetRandomDamageModifier() / 100.0;

    return finalDamage > 0.0
        ? max(1, static_cast<int>(finalDamage))
        : 0;
}








int TextBasedBattle::MoveResolver(
    Pokemon& attacker,
    Pokemon& defender,
    const Move& move
) const {
    int damage = 0;
    const bool isPhysical = hasCategory(move, MoveCategory::PHYSICAL);
    const bool isSpecial = hasCategory(move, MoveCategory::SPECIAL);

    if (isPhysical && isSpecial) {
        cout << "Invalid move configuration for " << move.name
             << ": move cannot be both PHYSICAL and SPECIAL." << endl;
        return 0;
    }

    if (isPhysical) {
        damage = calculatePhysicalDamage(attacker, defender, move);
        defender.currentHP = max(0, defender.currentHP - damage);
    } else if (isSpecial) {
        damage = calculateSpecialDamage(attacker, defender, move);
        defender.currentHP = max(0, defender.currentHP - damage);
    }

    if (hasCategory(move, MoveCategory::HEAL)) {
        attacker.currentHP += move.heal;
        attacker.currentHP = min(attacker.calculatedStats.hp, attacker.currentHP);
    }
    if (hasCategory(move, MoveCategory::STATUS)) {

    }

    (void)defender;
    return damage;
}





namespace {
bool isPrimaryStatusEffect(MoveEffect effect) {
    return effect == MoveEffect::BURN
        || effect == MoveEffect::FREEZE
        || effect == MoveEffect::PARALYZE
        || effect == MoveEffect::POISON
        || effect == MoveEffect::SLEEP;
}

bool isVolatileStatusEffect(VolatileStatus status) {
    return status != VolatileStatus::NONE;
}


void applyStatStageChange(Pokemon& pokemon, int& stage, int delta, const std::string& statName, std::string& statusMessage) {
    const int previousStage = stage;
    stage = std::clamp(stage + delta, -6, 6);
    if (stage == previousStage) {
        statusMessage = pokemon.nickname + "'s " + statName + " won't go any lower!";
        return;
    }
    statusMessage = pokemon.nickname + "'s " + statName + " fell!";
}
}


//status effects
void TextBasedBattle::HandleStatusEffects(
    const Move& move,
    Pokemon& pokemon,
    bool which
) {
    (void)which;
    StatusMessage.clear();

    if (move.effect == MoveEffect::NONE) {
        return;
    }

    if (isPrimaryStatusEffect(move.effect)) {
        if (pokemon.Status != MoveEffect::NONE) {
            StatusMessage = pokemon.nickname
                + " already has a status condition, so the new status could not be applied!";
            return;
        }

        if (move.effect == MoveEffect::BURN) {
            pokemon.Status = MoveEffect::BURN;
            StatusMessage = pokemon.nickname + " was burned!";
        } else if (move.effect == MoveEffect::FREEZE) {
            pokemon.Status = MoveEffect::FREEZE;
            StatusMessage = pokemon.nickname + " is frozen solid!";
        } else if (move.effect == MoveEffect::PARALYZE) {
            pokemon.Status = MoveEffect::PARALYZE;
            StatusMessage = pokemon.nickname + " is paralysed!";
        } else if (move.effect == MoveEffect::POISON) {
            pokemon.Status = MoveEffect::POISON;
            StatusMessage = pokemon.nickname + " was poisoned!";
        } else if (move.effect == MoveEffect::SLEEP) {
            pokemon.Status = MoveEffect::SLEEP;
            std::uniform_int_distribution<int> sleepDistribution(1, 5);
            pokemon.sleepTurns = sleepDistribution(generator);
            StatusMessage = pokemon.nickname + " fell asleep!";
        }
        return;
    }

    if (move.effect == MoveEffect::LOWER_ATTACK) {
        applyStatStageChange(pokemon, pokemon.attackStage, -1, "Attack", StatusMessage);
    } else if (move.effect == MoveEffect::LOWER_SP_DEFENSE) {
        applyStatStageChange(pokemon, pokemon.spDefenseStage, -1, "Sp. Def", StatusMessage);
    } else if (move.effect == MoveEffect::LOWER_SPEED) {
        applyStatStageChange(pokemon, pokemon.speedStage, -1, "Speed", StatusMessage);
    } else if (move.effect == MoveEffect::HIGH_CRITICAL) {
        StatusMessage.clear();
    }
}




//volatile effects
void TextBasedBattle::HandleVolatileStatusEffects(
    const Move& move,
    Pokemon& pokemon
) {
    SecondaryStatusMessage.clear();
    if (!isVolatileStatusEffect(move.volatileStatus)) {
        return;
    }

    const bool alreadyActive =
        std::find(pokemon.volatileStatuses.begin(), pokemon.volatileStatuses.end(), move.volatileStatus)
        != pokemon.volatileStatuses.end();

    if (!alreadyActive) {
        pokemon.volatileStatuses.push_back(move.volatileStatus);
    }

    switch (move.volatileStatus) {
        case VolatileStatus::CONFUSION: {
            if (alreadyActive) {
                SecondaryStatusMessage = pokemon.nickname + " is already confused!";
                break;
            }
            std::uniform_int_distribution<int> durationDistribution(2, 5);
            pokemon.confusionTurnsRemaining = durationDistribution(generator);
            SecondaryStatusMessage = pokemon.nickname + " became confused!";
            BattleLog.push_back(SecondaryStatusMessage);
            break;
        }
        case VolatileStatus::DROWSY:
            SecondaryStatusMessage = pokemon.nickname + " is drowsy!";
            BattleLog.push_back(SecondaryStatusMessage);
            break;
        case VolatileStatus::BIND:
            SecondaryStatusMessage = pokemon.nickname + " is bound!";
            BattleLog.push_back(SecondaryStatusMessage);

            pokemon.currentHP = max(0, pokemon.currentHP - pokemon.currentHP / 8);
            break;
        case VolatileStatus::CANT_ESCAPE:
            //COMPLICAED
        case VolatileStatus::CURSED:
            //HELLA COMPLICATED
        case VolatileStatus::EMBARGO:
            //INSUFFICIENT MECHANICS ADDED
        case VolatileStatus::ENCORE:
            //LATER
        case VolatileStatus::FLINCH:
        case VolatileStatus::FUTURE_ATTACK:
        case VolatileStatus::IDENTIFIED:
        case VolatileStatus::LEECH_SEED:
        case VolatileStatus::LOCKED_ON:
        case VolatileStatus::MOVE_DISABLED:
        case VolatileStatus::NIGHTMARE:
        case VolatileStatus::TAUNTED:
        case VolatileStatus::SPIKES:
        case VolatileStatus::STEALTH_ROCK:
        case VolatileStatus::TOXIC_SPIKES:
        case VolatileStatus::STICKY_WEBS:
        case VolatileStatus::CHARGING:
        case VolatileStatus::CRITICAL_HIT_RATIO_BOOST:
        case VolatileStatus::DESTINY_BOUND:
        case VolatileStatus::ELECTRIC_BOOST:
        case VolatileStatus::FLASH_FIRE:
        case VolatileStatus::INGRAINED:
        case VolatileStatus::LASER_FOCUS:
        case VolatileStatus::MINIMIZED:
        case VolatileStatus::RAMPAGING:
        case VolatileStatus::RECHARGING:
        case VolatileStatus::SEALING_OFF:
        case VolatileStatus::SKY_HIGH:
        case VolatileStatus::STOCKPILING:
        case VolatileStatus::SUBMERGED:
        case VolatileStatus::UNDERGROUND:
        case VolatileStatus::UPROAR:
        case VolatileStatus::LIGHT_SCREEN:
        case VolatileStatus::AURORA_VIEL:
        case VolatileStatus::REFLECT:
        case VolatileStatus::SAFEGUARD:
        case VolatileStatus::TAILWIND:
        case VolatileStatus::FAIRY_LOCKED:
        case VolatileStatus::JAW_LOCK:
        case VolatileStatus::TRICK_ROOM:
        case VolatileStatus::WONDER_ROOM:
            break;
        case VolatileStatus::NONE:
            break;
    }
}



//game loop
void TextBasedBattle::startBattle() {
    const auto displayHP = [this]() {
        cout << pokemon1.nickname << " (Lv. " << pokemon1.level << ") HP: "
             << pokemon1.currentHP << "/" << pokemon1.calculatedStats.hp << "\n";
        cout << pokemon2.nickname << " (Lv. " << pokemon2.level << ") HP: "
             << pokemon2.currentHP << "/" << pokemon2.calculatedStats.hp << "\n";
    };
    const auto reportFainted = [this]() {
        bool someoneFainted = false;
        if (pokemon1.currentHP <= 0) {
            cout << pokemon1.nickname << " fainted!\n";
            someoneFainted = true;
        }
        if (pokemon2.currentHP <= 0) {
            cout << pokemon2.nickname << " fainted!\n";
            someoneFainted = true;
        }
        return someoneFainted;
    };

    cout << "\n=== Battle started ===\n"
         << pokemon1.nickname << " (Lv. " << pokemon1.level << ") vs. "
         << pokemon2.nickname << " (Lv. " << pokemon2.level << ")\n\n";
    displayHP();
    pauseForUi();

    bool noMovesRemaining = false;
    int turnNumber = 1;

    while (pokemon1.currentHP > 0 && pokemon2.currentHP > 0) {
        cout << "\n--- Turn " << turnNumber++ << " ---\n";
        displayHP();
        Pokemon1CanAttack = true;
        Pokemon2CanAttack = true;

        const auto chooseMove = [this](Pokemon& pokemon) {
            bool hasPP = false;
            for (const PokemonMove& learnedMove : pokemon.learnedMoves) {
                if (learnedMove.currentPP > 0) {
                    hasPP = true;
                    break;
                }
            }

            if (!hasPP) {
                cout << pokemon.nickname << " has no moves with PP remaining.\n";
                return -1;
            }

            cout << "\nChoose a move for " << pokemon.nickname << ":\n";
            for (size_t i = 0; i < pokemon.learnedMoves.size(); ++i) {
                const PokemonMove& learnedMove = pokemon.learnedMoves[i];
                const Move& move = database.getMove(learnedMove.moveID);
                cout << "  " << i + 1 << ". " << move.name << " (PP: "
                     << learnedMove.currentPP << "/" << move.pp << ")\n";
            }

            int moveChoice = 0;
            while (true) {
                cin >> moveChoice;
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                } else if (
                    moveChoice >= 1
                    && moveChoice <= static_cast<int>(pokemon.learnedMoves.size())
                    && pokemon.learnedMoves[moveChoice - 1].currentPP > 0
                ) {
                    return moveChoice - 1;
                }

                cout << "Invalid move choice or no PP remaining. Choose again: ";
            }
        };

        const int moveIndex1 = chooseMove(pokemon1);
        const int moveIndex2 = chooseMove(pokemon2);
        if (moveIndex1 < 0 && moveIndex2 < 0) {
            noMovesRemaining = true;
            break;
        }

        const Move* move1 = moveIndex1 >= 0
            ? &database.getMove(pokemon1.learnedMoves[moveIndex1].moveID)
            : nullptr;
        const Move* move2 = moveIndex2 >= 0
            ? &database.getMove(pokemon2.learnedMoves[moveIndex2].moveID)
            : nullptr;

        const auto executeMove = [this](
            Pokemon& attacker,
            Pokemon& defender,
            PokemonMove& learnedMove,
            const Move& move,
            bool attackerIsPokemon1
        ) {
            bool& canAttack = attackerIsPokemon1 ? Pokemon1CanAttack : Pokemon2CanAttack;
            if (!canAttack) {
                return;
            }

            if (attacker.Status == MoveEffect::FREEZE) {
                std::uniform_int_distribution<int> thawDistribution(1, 100);
                if (thawDistribution(generator) <= 20) {
                    attacker.Status = MoveEffect::NONE;
                    cout << attacker.nickname << " thawed out!\n";
                } else {
                    canAttack = false;
                    cout << attacker.nickname << " is frozen solid!\n";
                }
            } else if (attacker.Status == MoveEffect::SLEEP) {
                canAttack = false;
                cout << attacker.nickname << " is fast asleep.\n";
                attacker.sleepTurns = max(0, attacker.sleepTurns - 1);
                if (attacker.sleepTurns <= 0) {
                    attacker.Status = MoveEffect::NONE;
                    cout << attacker.nickname << " woke up!\n";
                }
            } else if (attacker.Status == MoveEffect::PARALYZE) {
                std::uniform_int_distribution<int> distribution(1, 4);
                if (distribution(generator) == 1) {
                    canAttack = false;
                    cout << attacker.nickname << " is paralysed and can't move!\n";
                }
            }

            if (canAttack && attacker.confusionTurnsRemaining > 0) {
                cout << attacker.nickname << " is confused!\n";
                std::uniform_int_distribution<int> confusionDistribution(1, 2);
                const bool hurtItself = confusionDistribution(generator) == 1;
                --attacker.confusionTurnsRemaining;

                if (hurtItself) {
                    --learnedMove.currentPP;
                    const int attack = max(1, attacker.calculatedStats.attack);
                    const int defense = max(1, attacker.calculatedStats.defense);
                    const double baseDamage =
                        ((2.0 * max(1, attacker.level) / 5.0 + 2.0) * 40 * attack / defense)
                        / 50.0 + 2.0;
                    const int damage = max(1, static_cast<int>(baseDamage));
                    attacker.currentHP = max(0, attacker.currentHP - damage);
                    cout << attacker.nickname << " hurt itself in its confusion for "
                         << damage << " damage!\n";
                    canAttack = false;
                } else {
                    cout << attacker.nickname << " fought through the confusion.\n";
                }

                if (attacker.confusionTurnsRemaining == 0) {
                    attacker.volatileStatuses.erase(
                        std::remove(
                            attacker.volatileStatuses.begin(),
                            attacker.volatileStatuses.end(),
                            VolatileStatus::CONFUSION
                        ),
                        attacker.volatileStatuses.end()
                    );
                    cout << attacker.nickname << " snapped out of its confusion!\n";
                }
            }

            if (!canAttack) {
                pauseForUi();
                return;
            }

            --learnedMove.currentPP;

            bool hit = move.accuracy >= 100;
            if (!hit && move.accuracy > 0) {
                std::uniform_int_distribution<int> distribution(1, 100);
                hit = distribution(generator) <= move.accuracy;
            }
            if (!hit) {
                cout << attacker.nickname << "'s " << move.name << " missed!\n";
                pauseForUi();
                return;
            }

            cout << attacker.nickname << " used " << move.name << "!\n";
            const bool isPhysical = hasCategory(move, MoveCategory::PHYSICAL);
            const bool isSpecial = hasCategory(move, MoveCategory::SPECIAL);
            const bool isHeal = hasCategory(move, MoveCategory::HEAL);
            const bool isStatus = hasCategory(move, MoveCategory::STATUS);
            const bool invalidDamageConfig = isPhysical && isSpecial;
            const int hpBeforeHeal = attacker.currentHP;

            const int damage = MoveResolver(attacker, defender, move);

            if ((isPhysical || isSpecial) && !invalidDamageConfig) {
                cout << damage << " damage dealt.\n";
            }

            if (isHeal) {
                const int hpRestored = attacker.currentHP - hpBeforeHeal;
                cout << attacker.nickname << " restored " << hpRestored << " HP!\n";
            }

            if (isStatus && !isPhysical && !isSpecial && !isHeal) {
                // Status moves do not display a damage message.
            }

            if (defender.currentHP > 0 && move.effect != MoveEffect::NONE) {
                bool effectApplied = move.effectChance >= 100;
                if (!effectApplied && move.effectChance > 0) {
                    std::uniform_int_distribution<int> distribution(1, 100);
                    effectApplied = distribution(generator) <= move.effectChance;
                }
                if (effectApplied) {
                    HandleStatusEffects(move, defender, !attackerIsPokemon1);
                    if (!StatusMessage.empty()) {
                        cout << StatusMessage << endl;
                        StatusMessage.clear();
                    }
                }
            }

            if (defender.currentHP > 0 && move.volatileStatus != VolatileStatus::NONE) {
                bool effectApplied = move.volatileStatusChance >= 100;
                if (!effectApplied && move.volatileStatusChance > 0) {
                    std::uniform_int_distribution<int> distribution(1, 100);
                    effectApplied = distribution(generator) <= move.volatileStatusChance;
                }
                if (effectApplied) {
                    HandleVolatileStatusEffects(move, defender);
                    if (!SecondaryStatusMessage.empty()) {
                        cout << SecondaryStatusMessage << "\n";
                        SecondaryStatusMessage.clear();
                    }
                }
            }

            pauseForUi();
        };

        if (move1 != nullptr && move2 != nullptr) {
            const TurnOrder turnOrder = determineTurnOrder(pokemon1, pokemon2, *move1, *move2);
            if (turnOrder == TurnOrder::FIRST_POKEMON) {
                executeMove(pokemon1, pokemon2, pokemon1.learnedMoves[moveIndex1], *move1, true);
                displayHP();
                if (reportFainted()) {
                    break;
                }
                executeMove(pokemon2, pokemon1, pokemon2.learnedMoves[moveIndex2], *move2, false);
                displayHP();
                if (reportFainted()) {
                    break;
                }
            } else {
                executeMove(pokemon2, pokemon1, pokemon2.learnedMoves[moveIndex2], *move2, false);
                displayHP();
                if (reportFainted()) {
                    break;
                }
                executeMove(pokemon1, pokemon2, pokemon1.learnedMoves[moveIndex1], *move1, true);
                displayHP();
                if (reportFainted()) {
                    break;
                }
            }
        } else if (move1 != nullptr) {
            executeMove(pokemon1, pokemon2, pokemon1.learnedMoves[moveIndex1], *move1, true);
            displayHP();
            if (reportFainted()) {
                break;
            }
        } else {
            executeMove(pokemon2, pokemon1, pokemon2.learnedMoves[moveIndex2], *move2, false);
            displayHP();
            if (reportFainted()) {
                break;
            }
        }

        const auto applyEndOfTurnStatusDamage = [this](Pokemon& pokemon) {
            if (pokemon.currentHP <= 0) {
                return;
            }
            if (pokemon.Status == MoveEffect::BURN) {
                const int damage = max(1, pokemon.calculatedStats.hp / 16);
                pokemon.currentHP = max(0, pokemon.currentHP - damage);
                cout << pokemon.nickname << " is hurt by its burn (" << damage << " damage).\n\n";
            } else if (pokemon.Status == MoveEffect::POISON) {
                const int damage = max(1, pokemon.calculatedStats.hp / 16);
                pokemon.currentHP = max(0, pokemon.currentHP - damage);
                cout << pokemon.nickname << " is hurt by poison (" << damage << " damage).\n\n";
            }
        };

        applyEndOfTurnStatusDamage(pokemon1);
        applyEndOfTurnStatusDamage(pokemon2);

        displayHP();
        pauseForUi();
        if (reportFainted()) {
            break;
        }
    }

    if (noMovesRemaining) {
        cout << "\nThe battle ended because neither Pokemon has PP remaining.\n";
    }

    if (pokemon1.currentHP <= 0 && pokemon2.currentHP <= 0) {
        cout << "\nThe battle ended in a draw!\n";
    } else if (pokemon1.currentHP <= 0) {
        cout << "\n" << pokemon2.nickname << " wins the battle!\n";
        cout << "=== Battle ended ===\n";
    } else if (pokemon2.currentHP <= 0) {
        cout << "\n" << pokemon1.nickname << " wins the battle!\n";
        cout << "=== Battle ended ===\n";
    }
}
