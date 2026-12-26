#include "battleInstance.h"
#include "typeEffectiveness.h"
#include "damageCalc.h"
#include <random>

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
        if (move.power > 0) {


            if (randomNumber < move.accuracy) {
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

        } else if (move.heal > 0) {
            if (randomNumber < move.accuracy) {
                const bool isMissed = false;              //report
                const bool isCrit = false;                //report
                const double typeEffectiveness = 1.0;     //report

                const double heal = player1Party[player1ActiveIndex].currentHP * move.heal;
                int finalHeal = static_cast<int>(heal);
                player1Party[player1ActiveIndex].currentHP += finalHeal;
                

            }
        }
    }
}