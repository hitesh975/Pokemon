#include "battleInstance.h"
#include "typeEffectiveness.h"
#include "damageCalc.h"
#include <random>
#include "moves.h"
#include <algorithm>

std::random_device rd;
std::mt19937 gen(rd());




battleInstance::battleInstance(
    std::vector<Pokemon>& player1Party,
    std::vector<Pokemon>& player2Party
) : player1Party(player1Party), player2Party(player2Party) {}

void battleInstance::player1Turn(
    const Move& move, const Item& item
) {
    std::uniform_int_distribution<> dist(1, 100);
    int randomNumber = dist(gen);
    if (!move.name.empty()) {
        switch (player1Party[player1ActiveIndex].Status) {
            case MoveEffect::FREEZE:
            case MoveEffect::SLEEP:
            case MoveEffect::PARALYZE:
                return;
            default:
                break;
        }
        if (move.category == MoveCategory::PHYSICAL || move.category == MoveCategory::SPECIAL) {

            

            if (randomNumber < move.accuracy) {

                if (find(
                    player2Party[player2ActiveIndex].types.begin(),
                    player2Party[player2ActiveIndex].types.end(),
                    PokemonType::GHOST
                    ) != player2Party[player2ActiveIndex].types.end()) {
                        const bool isMissed = false;                //report
                        const bool isCrit = false;                  //report
                        const bool isFaintedThisTurn = false;       //report
                        return;
                }
                const bool isMissed = false; //report to battle.cpp
                const bool isCrit = getCrit(move); // report to battle.cpp
                const double typeEffectiveness = TypeEffectivenessCalculator(move, player2Party[player2ActiveIndex]);

                const int damage = damageCalculator(player1Party[player1ActiveIndex], player2Party[player2ActiveIndex], move, typeEffectiveness, isCrit);
                player2Party[player2ActiveIndex].currentHP -= damage; //report to battle.cpp

                if (player2Party[player2ActiveIndex].currentHP <= 0) {
                    player2Party[player2ActiveIndex].currentHP = 0;
                    bool isFaintedThisTurn = true; //report
                } else {
                    bool isFaintedThisTurn = false; //to battle.cpp
                }

                
            }

        } 
        if (move.category == MoveCategory::HEAL) {
            if (randomNumber < move.accuracy) {
                const bool isMissed = false;              //report
                const bool isCrit = false;                //report
                const double typeEffectiveness = 1.0;     //report

                const double heal = player1Party[player1ActiveIndex].currentHP * move.heal;
                int finalHeal = static_cast<int>(heal);
                player1Party[player1ActiveIndex].currentHP += finalHeal;
                
            }
        } 

        //apply functionality remaining
        if (move.effect != MoveEffect::NONE) {
            if (player2Party[player2ActiveIndex].Status == MoveEffect::NONE){
                std::uniform_int_distribution<> dist(1, 100);
                int randomNumber = dist(gen);
                
                if (randomNumber < move.effectChance) {
                    switch (move.effect) {
                        case MoveEffect::BURN:
                            player2Party[player2ActiveIndex].Status = MoveEffect::BURN;
                            break;
                        case MoveEffect::FREEZE:
                            player2Party[player2ActiveIndex].Status = MoveEffect::FREEZE;
                            break;
                        case MoveEffect::PARALYZE:
                            player2Party[player2ActiveIndex].Status = MoveEffect::PARALYZE;
                            break;
                        case MoveEffect::POISON:
                            player2Party[player2ActiveIndex].Status = MoveEffect::POISON;
                            break;
                        case MoveEffect::SLEEP:
                            player2Party[player2ActiveIndex].Status = MoveEffect::SLEEP;
                            break;
                        default:
                            break;
                    }
                }
            }   
        }

        if (move.volatileStatus != VolatileStatus::NONE) {
            std::uniform_int_distribution<> dist(1, 100);
            int randomNumber = dist(gen);

            if (randomNumber < move.volatileStatusChance) {
                auto& volatileStatuses = player2Party[player2ActiveIndex].volatileStatuses;
                const bool alreadyActive = find(
                    volatileStatuses.begin(),
                    volatileStatuses.end(),
                    move.volatileStatus
                ) != volatileStatuses.end();

                if (!alreadyActive) {
                    volatileStatuses.push_back(move.volatileStatus);
                }

                switch (move.volatileStatus) {
                    case VolatileStatus::CONFUSION:
                        if (!alreadyActive) {
                            std::uniform_int_distribution<> confusionDist(2, 5);
                            player2Party[player2ActiveIndex].confusionTurnsRemaining = confusionDist(gen);
                        }
                        break;
                    case VolatileStatus::DROWSY:
                    case VolatileStatus::BIND:
                        break;
                    case VolatileStatus::CANT_ESCAPE:
                    case VolatileStatus::CURSED:
                    case VolatileStatus::EMBARGO:
                    case VolatileStatus::ENCORE:
                    case VolatileStatus::FLINCH:
                    case VolatileStatus::FUTURE_ATTACK:
                    case VolatileStatus::IDENTIFIED:
                    case VolatileStatus::LEECH_SEED:
                    case VolatileStatus::LOCKED_ON:
                    case VolatileStatus::MOVE_DISABLED:
                    case VolatileStatus::NIGHTMARE:
                    case VolatileStatus::TAUNTED:
                    case VolatileStatus::LOWER_ATTACK:
                    case VolatileStatus::LOWER_SP_DEFENSE:
                    case VolatileStatus::LOWER_SPEED:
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
                    case VolatileStatus::HIGH_CRITICAL:
                    case VolatileStatus::LIGHT_SCREEN:
                    case VolatileStatus::AURORA_VEIL:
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
        }
    }
}