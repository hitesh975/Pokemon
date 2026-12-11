#include "Battle.h"
#include "damageCalc.h"
using namespace std;
#include "BattleEvent.h"
#include "item.h"
#include "itemCategory.h"



Battle::Battle(const std::vector<Pokemon>& player1Party, const std::vector<Pokemon>& player2Party)
    : player1Party(const_cast<std::vector<Pokemon>&>(player1Party)),
      player2Party(const_cast<std::vector<Pokemon>&>(player2Party)),
      player1ActiveIndex(0), player2ActiveIndex(0) {}

void Battle::StartBattle() {
    player1ActiveIndex = 0;
    player2ActiveIndex = 0;

    BattleEvent event;
    event.type = BattleEventType::BATTLE_STARTED;
    event.message = "The battle has started between " + player1Party.at(player1ActiveIndex).nickname + " and " + player2Party.at(player2ActiveIndex).nickname + "!";

    battleLog.push_back(event);
}

void Battle::Player1Turn (Move& move, string item) {
    //used move
    if (move.name != "") {
        BattleEvent event;
        event.type = BattleEventType::MOVE_USED;
        event.message = player1Party.at(player1ActiveIndex).nickname + " used " + move.name + "!";
        battleLog.push_back(event);
    }
    if (item != "") {
        BattleEvent event;
        event.type = BattleEventType::ITEM_USED;
        event.message = "Player 1 used " + item + "!";
        battleLog.push_back(event);
    }
}

