#include "Battle.h"
#include "damageCalc.h"
#include "BattleEvent.h"
#include "item.h"
#include "itemCategory.h"
#include <stdexcept>
using namespace std;


// Remaining announcements:
// - Move missed
// - Critical hit
// - Damage dealt
// - Pokémon fainted
// - Pokémon switched
// - Pokémon sent out
// - Battle ended (victory/defeat)


Battle::Battle(std::vector<Pokemon>& player1Party,
               std::vector<Pokemon>& player2Party)
    : player1Party(player1Party),
      player2Party(player2Party),
      player1ActiveIndex(0),
      player2ActiveIndex(0)
{}

void Battle::StartBattle() {
    battleLog.clear();

    if (player1Party.empty() || player2Party.empty()) {
        throw std::invalid_argument("Cannot start a battle with an empty party.");
    }

    player1ActiveIndex = 0;
    player2ActiveIndex = 0;

    BattleEvent event;
    event.type = BattleEventType::BATTLE_STARTED;
    event.message = "The battle has started between " + player1Party.at(player1ActiveIndex).nickname + " and " + player2Party.at(player2ActiveIndex).nickname + "!";

    battleLog.push_back(event);
}

void Battle::Player1Turn (const Move& move, const Item& item, double effectiveness) {
    //used move
    if (move.name != "") {
        BattleEvent event;
        event.type = BattleEventType::MOVE_USED;
        event.message = player1Party.at(player1ActiveIndex).nickname + " used " + move.name + "!";
        battleLog.push_back(event);

        //display type effectivenes
        if (effectiveness != 1.0) {
            BattleEvent typeEffectEvent;
            typeEffectEvent.type = BattleEventType::TYPE_EFFECTIVENESS;
            if (effectiveness == 0.0) {
                typeEffectEvent.message = "It had no effect!";
            } else if (effectiveness > 1.0) {
                typeEffectEvent.message = "It's super effective!";
            } else if (effectiveness < 1.0) {
                typeEffectEvent.message = "It's not very effective...";
            }
            battleLog.push_back(typeEffectEvent);
        }
        //display follow up announcements
        if (!move.followUpMessage.empty()) {
            BattleEvent followUpEvent;
            followUpEvent.type = BattleEventType::FOLLOW_UP_ANNOUNCEMENT;
            followUpEvent.message = move.followUpMessage;
            battleLog.push_back(followUpEvent);
        }

    } else if (item.name != "") {
        BattleEvent event;
        event.type = BattleEventType::ITEM_USED;
        event.message = "Player 1 used " + item.name + "!";
        battleLog.push_back(event);
        

        //display result
        if (item.itemFunction == ItemFunction::HEAL_HP) {
            BattleEvent itemEffectEvent;
            itemEffectEvent.type = BattleEventType::ITEM_EFFECT;
            itemEffectEvent.message = player1Party.at(player1ActiveIndex).nickname + " restored " + std::to_string(item.itemFunctionValue) + " HP!";
            battleLog.push_back(itemEffectEvent);
        } else if (item.itemFunction == ItemFunction::HEAL_HP_PERCENT) {
            BattleEvent itemEffectEvent;
            itemEffectEvent.type = BattleEventType::ITEM_EFFECT;
            itemEffectEvent.message = player1Party.at(player1ActiveIndex).nickname + " restored " + std::to_string(item.itemFunctionValue) + "% of maximum HP!";
            battleLog.push_back(itemEffectEvent);
        } else if (item.itemFunction == ItemFunction::HEAL_STATUS) {
            BattleEvent itemEffectEvent;
            itemEffectEvent.type = BattleEventType::ITEM_EFFECT;
            itemEffectEvent.message = "Player 1 used " + item.name + " to cure a status condition!";
            battleLog.push_back(itemEffectEvent);
        } else if (item.itemFunction == ItemFunction::CATCH_POKEMON) {
            BattleEvent itemEffectEvent;
            itemEffectEvent.type = BattleEventType::ITEM_EFFECT;
            itemEffectEvent.message = "Player 1 attempted to catch the opposing Pokémon!";
            battleLog.push_back(itemEffectEvent);
        } else if (item.itemFunction == ItemFunction::EVOLVE_POKEMON) {
            BattleEvent itemEffectEvent;
            itemEffectEvent.type = BattleEventType::ITEM_EFFECT;
            itemEffectEvent.message = player1Party.at(player1ActiveIndex).nickname + " is evolving!";
            battleLog.push_back(itemEffectEvent); //NNEDSSSSSSS IMPORVEMENTSSSSSSSSS
        } else if (item.itemFunction == ItemFunction::REVIVE_POKEMON) {
            BattleEvent itemEffectEvent;
            itemEffectEvent.type = BattleEventType::ITEM_EFFECT;
            itemEffectEvent.message = player1Party.at(player1ActiveIndex).nickname + " has been revived!";
            battleLog.push_back(itemEffectEvent);
        } else if (item.itemFunction == ItemFunction::RESTORE_PP) {
            BattleEvent itemEffectEvent;
            itemEffectEvent.type = BattleEventType::ITEM_EFFECT;
            itemEffectEvent.message = "Player 1's " + player1Party.at(player1ActiveIndex).nickname + "'s PP was recovered!";
            battleLog.push_back(itemEffectEvent);
        }
    }
}

void Battle::Player2Turn (const Move& move, const Item& item, double effectiveness) {
    //used move
    if (move.name != "") {
        BattleEvent event;
        event.type = BattleEventType::MOVE_USED;
        event.message = player2Party.at(player2ActiveIndex).nickname + " used " + move.name + "!";
        battleLog.push_back(event);

        //display type effectivenes
        if (effectiveness != 1.0) {
            BattleEvent typeEffectEvent;
            typeEffectEvent.type = BattleEventType::TYPE_EFFECTIVENESS;
            if (effectiveness == 0.0) {
                typeEffectEvent.message = "It had no effect!";
            } else if (effectiveness > 1.0) {
                typeEffectEvent.message = "It's super effective!";
            } else if (effectiveness < 1.0) {
                typeEffectEvent.message = "It's not very effective...";
            }
            battleLog.push_back(typeEffectEvent);
        }

        //display follow up announcements
        if (!move.followUpMessage.empty()) {
            BattleEvent followUpEvent;
            followUpEvent.type = BattleEventType::FOLLOW_UP_ANNOUNCEMENT;
            followUpEvent.message = move.followUpMessage;
            battleLog.push_back(followUpEvent);
        }
    } else if (item.name != "") {
        BattleEvent event;
        event.type = BattleEventType::ITEM_USED;
        event.message = "Player 2 used " + item.name + "!";
        battleLog.push_back(event);

        //display result
        if (item.itemFunction == ItemFunction::HEAL_HP) {
            BattleEvent itemEffectEvent;
            itemEffectEvent.type = BattleEventType::ITEM_EFFECT;
            itemEffectEvent.message = player2Party.at(player2ActiveIndex).nickname + " restored " + std::to_string(item.itemFunctionValue) + " HP!";
            battleLog.push_back(itemEffectEvent);
        } else if (item.itemFunction == ItemFunction::HEAL_HP_PERCENT) {
            BattleEvent itemEffectEvent;
            itemEffectEvent.type = BattleEventType::ITEM_EFFECT;
            itemEffectEvent.message = player2Party.at(player2ActiveIndex).nickname + " restored " + std::to_string(item.itemFunctionValue) + "% of maximum HP!";
            battleLog.push_back(itemEffectEvent);
        } else if (item.itemFunction == ItemFunction::HEAL_STATUS) {
            BattleEvent itemEffectEvent;
            itemEffectEvent.type = BattleEventType::ITEM_EFFECT;
            itemEffectEvent.message = "Player 2 used " + item.name + " to cure a status condition!";
            battleLog.push_back(itemEffectEvent);
        } else if (item.itemFunction == ItemFunction::CATCH_POKEMON) {
            BattleEvent itemEffectEvent;
            itemEffectEvent.type = BattleEventType::ITEM_EFFECT;
            itemEffectEvent.message = "Player 2 attempted to catch the opposing Pokémon!";
            battleLog.push_back(itemEffectEvent);
        } else if (item.itemFunction == ItemFunction::EVOLVE_POKEMON) {
            BattleEvent itemEffectEvent;
            itemEffectEvent.type = BattleEventType::ITEM_EFFECT;
            itemEffectEvent.message = player2Party.at(player2ActiveIndex).nickname + " is evolving!";
            battleLog.push_back(itemEffectEvent);
        } else if (item.itemFunction == ItemFunction::REVIVE_POKEMON) {
            BattleEvent itemEffectEvent;
            itemEffectEvent.type = BattleEventType::ITEM_EFFECT;
            itemEffectEvent.message = player2Party.at(player2ActiveIndex).nickname + " has been revived!";
            battleLog.push_back(itemEffectEvent);
        } else if (item.itemFunction == ItemFunction::RESTORE_PP) {
            BattleEvent itemEffectEvent;
            itemEffectEvent.type = BattleEventType::ITEM_EFFECT;
            itemEffectEvent.message = "Player 2's " + player2Party.at(player2ActiveIndex).nickname + "'s PP was recovered!";
            battleLog.push_back(itemEffectEvent);
        }
    }
}

