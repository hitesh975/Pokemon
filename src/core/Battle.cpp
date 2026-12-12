#include "Battle.h"
#include "damageCalc.h"
using namespace std;
#include "BattleEvent.h"
#include "item.h"
#include "itemCategory.h"



Battle::Battle(std::vector<Pokemon>& player1Party,
               std::vector<Pokemon>& player2Party)
    : player1Party(player1Party),
      player2Party(player2Party),
      player1ActiveIndex(0),
      player2ActiveIndex(0)
{}

void Battle::StartBattle() {
    player1ActiveIndex = 0;
    player2ActiveIndex = 0;

    BattleEvent event;
    event.type = BattleEventType::BATTLE_STARTED;
    event.message = "The battle has started between " + player1Party.at(player1ActiveIndex).nickname + " and " + player2Party.at(player2ActiveIndex).nickname + "!";

    battleLog.push_back(event);
}

void Battle::Player1Turn (Move& move, Item item) {
    //used move
    if (move.name != "") {
        BattleEvent event;
        event.type = BattleEventType::MOVE_USED;
        event.message = player1Party.at(player1ActiveIndex).nickname + " used " + move.name + "!";
        battleLog.push_back(event);

        //display type effectiveness
        
        //display follow up announcements
        if (!move.followUpMessage.empty()) {
            BattleEvent followUpEvent;
            followUpEvent.type = BattleEventType::FOLLOW_UP_ANNOUNCEMENT;
            followUpEvent.message = move.followUpMessage;
            battleLog.push_back(followUpEvent);
        }

    }
    if (item.name != "") {
        BattleEvent event;
        event.type = BattleEventType::ITEM_USED;
        event.message = "Player 1 used " + item.name + "!";
        battleLog.push_back(event);
        

        //display result
    }
}

