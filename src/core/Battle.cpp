#include "Battle.h"
#include "damageCalc.h"
#include "BattleEvent.h"
#include "item.h"
#include "itemCategory.h"
#include <stdexcept>
using namespace std;


// Remaining announcements:
// - Damage dealt (later)
// - Pokémon switched (need a helper function?)
// - Pokémon sent out (not applicable rn)
// - Battle ended (victory/defeat) (dependent on pokemon switching helper if it exists)

void Battle::SwitchPokemon(
    std::vector<Pokemon>& party,
    int& activeIndex,
    int newIndex,
    SwitchReason reason
) {
    if (newIndex < 0 || static_cast<size_t>(newIndex) >= party.size()){
        throw std::out_of_range("Invalid Pokémon index for switching.");
    }

    if (party[newIndex].currentHP <= 0) {
        throw std::invalid_argument("Cannot switch to a fainted Pokémon.");
    }

    if (newIndex == activeIndex) {
        throw std::invalid_argument("Cannot switch to the same Pokémon.");
    }

    // Log the switch event
    
    

    // Perform the switch
    activeIndex = newIndex;
}

void Battle::Player1Switch(int newIndex, SwitchReason reason) {
    SwitchPokemon(player1Party, player1ActiveIndex, newIndex, reason);
}

void Battle::Player2Switch(int newIndex, SwitchReason reason) {
    SwitchPokemon(player2Party, player2ActiveIndex, newIndex, reason);
}

Battle::Battle(std::vector<Pokemon>& player1Party,
               std::vector<Pokemon>& player2Party
            )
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

void Battle::Player1Turn (
    const Move& move, 
    const Item& item, 
    double effectiveness, 
    bool isMissed, 
    bool isCritical,
    int newIndex,
    SwitchReason reason
) {

    //switched pokemon
    if (reason != SwitchReason::NOT_SWITCHED) {
        Player1Switch(newIndex, reason);
    }
    //used move
    if (move.name != "") {
        BattleEvent event;
        event.type = BattleEventType::MOVE_USED;
        event.message = player1Party.at(player1ActiveIndex).nickname + " used " + move.name + "!";
        battleLog.push_back(event);

        if (isMissed) {
            BattleEvent missEvent;
            missEvent.type = BattleEventType::MOVE_MISSED;
            missEvent.message = "It missed!";
            battleLog.push_back(missEvent);
        } else {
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

            if (isCritical) {
                BattleEvent critEvent;
                critEvent.type = BattleEventType::CRITICAL_HIT;
                critEvent.message = "It was a critical hit!";
                battleLog.push_back(critEvent);
            }

            
            //display follow up announcements
            if (!move.followUpMessage.empty()) {
                BattleEvent followUpEvent;
                followUpEvent.type = BattleEventType::FOLLOW_UP_ANNOUNCEMENT;
                followUpEvent.message = move.followUpMessage;
                battleLog.push_back(followUpEvent);
            }

            if (player2Party.at(player2ActiveIndex).currentHP <= 0) {
                BattleEvent faintEvent;
                faintEvent.type = BattleEventType::POKEMON_FAINTED;
                faintEvent.message = player2Party.at(player2ActiveIndex).nickname + " fainted!";
                battleLog.push_back(faintEvent);
            }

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





void Battle::Player2Turn (
    const Move& move, 
    const Item& item, 
    double effectiveness, 
    bool isMissed, 
    bool isCritical,
    int newIndex,
    SwitchReason reason
) {


    //switched pokemon
    if (reason != SwitchReason::NOT_SWITCHED) {
        Player2Switch(newIndex, reason);
    }

    //used move
    if (move.name != "") {
        BattleEvent event;
        event.type = BattleEventType::MOVE_USED;
        event.message = player2Party.at(player2ActiveIndex).nickname + " used " + move.name + "!";
        battleLog.push_back(event);


        if (isMissed) {
            BattleEvent missEvent;
            missEvent.type = BattleEventType::MOVE_MISSED;
            missEvent.message = "It missed!";
            battleLog.push_back(missEvent);
        } else {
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

            if (isCritical) {
                BattleEvent critEvent;
                critEvent.type = BattleEventType::CRITICAL_HIT;
                critEvent.message = "It was a critical hit!";
                battleLog.push_back(critEvent);
            }

            //display follow up announcements
            if (!move.followUpMessage.empty()) {
                BattleEvent followUpEvent;
                followUpEvent.type = BattleEventType::FOLLOW_UP_ANNOUNCEMENT;
                followUpEvent.message = move.followUpMessage;
                battleLog.push_back(followUpEvent);
            }

            if (player1Party.at(player1ActiveIndex).currentHP <= 0) {
                BattleEvent faintEvent;
                faintEvent.type = BattleEventType::POKEMON_FAINTED;
                faintEvent.message = player1Party.at(player1ActiveIndex).nickname + " fainted!";
                battleLog.push_back(faintEvent);
            }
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

