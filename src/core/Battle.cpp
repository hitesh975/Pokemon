
#include "Battle.h"
#include "BattleEvent.h"
#include "item.h"
#include "switchReason.h"

#include <stdexcept>
#include <string>

void Battle::SwitchPokemon(
    std::vector<Pokemon>& party,
    int& activeIndex,
    int newIndex,
    SwitchReason reason
) {
    if (newIndex < 0 ||
        static_cast<std::size_t>(newIndex) >= party.size()) {
        throw std::out_of_range("Invalid Pokémon index for switching.");
    }

    if (party.at(newIndex).currentHP <= 0) {
        throw std::invalid_argument("Cannot switch to a fainted Pokémon.");
    }

    if (newIndex == activeIndex) {
        throw std::invalid_argument("Cannot switch to the same Pokémon.");
    }

    const std::string oldName = party.at(activeIndex).nickname;
    const std::string newName = party.at(newIndex).nickname;

    BattleEvent event;
    event.type = BattleEventType::POKEMON_SWITCHED;

    switch (reason) {
        case SwitchReason::VOLUNTARY:
            event.message = "Come back, " + oldName + "! Go, " + newName + "!";
            break;

        case SwitchReason::FAINTED:
            event.message = oldName + " fainted! Go, " + newName + "!";
            break;

        case SwitchReason::FORCED_BY_OPPONENT:
            event.message = oldName + " was forced out! Go, " + newName + "!";
            break;

        case SwitchReason::PIVOT_MOVE:
            event.message = oldName + ", that's enough! Come back! Go, " + newName + "!";
            break;

        case SwitchReason::ABILITY:
            event.message = oldName + " was switched out by an ability! Go, " + newName + "!";
            break;

        case SwitchReason::ITEM:
            event.message = oldName + " was switched out using an item! Go, " + newName + "!";
            break;

        case SwitchReason::NOT_SWITCHED:
            throw std::invalid_argument("Cannot switch with NOT_SWITCHED reason.");
    }

    battleLog.push_back(event);

    activeIndex = newIndex;
}

void Battle::Player1Switch(int newIndex, SwitchReason reason) {
    SwitchPokemon(player1Party, player1ActiveIndex, newIndex, reason);
}

void Battle::Player2Switch(int newIndex, SwitchReason reason) {
    SwitchPokemon(player2Party, player2ActiveIndex, newIndex, reason);
}

Battle::Battle(
    std::vector<Pokemon>& player1Party,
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
    event.message =
        "The battle has started between " +
        player1Party.at(player1ActiveIndex).nickname +
        " and " +
        player2Party.at(player2ActiveIndex).nickname + "!";

    battleLog.push_back(event);
}

void Battle::GenerateTurnEvents(
    const std::vector<Pokemon>& attackerParty,
    int attackerActiveIndex,
    const std::vector<Pokemon>& defenderParty,
    int defenderActiveIndex,
    const Move& move,
    const Item& item,
    double effectiveness,
    bool isMissed,
    bool isCritical,
    const std::string& playerLabel,
    bool isFaintedThisTurn
) {
    const Pokemon& attacker = attackerParty.at(attackerActiveIndex);
    const Pokemon& defender = defenderParty.at(defenderActiveIndex);

    if (!move.name.empty()) {
        BattleEvent event;
        event.type = BattleEventType::MOVE_USED;
        event.message = attacker.nickname + " used " + move.name + "!";
        battleLog.push_back(event);

        if (isMissed) {
            BattleEvent missEvent;
            missEvent.type = BattleEventType::MOVE_MISSED;
            missEvent.message = "It missed!";
            battleLog.push_back(missEvent);
        }
        else {
            if (effectiveness != 1.0) {
                BattleEvent typeEffectEvent;
                typeEffectEvent.type = BattleEventType::TYPE_EFFECTIVENESS;

                if (effectiveness == 0.0) {
                    typeEffectEvent.message = "It had no effect!";
                }
                else if (effectiveness > 1.0) {
                    typeEffectEvent.message = "It's super effective!";
                }
                else {
                    typeEffectEvent.message = "It's not very effective...";
                }

                battleLog.push_back(typeEffectEvent);
            }

            if (isCritical && effectiveness != 0.0) {
                BattleEvent critEvent;
                critEvent.type = BattleEventType::CRITICAL_HIT;
                critEvent.message = "It was a critical hit!";
                battleLog.push_back(critEvent);
            }

            if (!move.followUpMessage.empty()) {
                BattleEvent followUpEvent;
                followUpEvent.type = BattleEventType::FOLLOW_UP_ANNOUNCEMENT;
                followUpEvent.message = move.followUpMessage;
                battleLog.push_back(followUpEvent);
            }

            if (isFaintedThisTurn) {
                BattleEvent faintEvent;
                faintEvent.type = BattleEventType::POKEMON_FAINTED;
                faintEvent.message = defender.nickname + " fainted!";
                battleLog.push_back(faintEvent);
            }
        }
    }
    else if (!item.name.empty()) {
        BattleEvent event;
        event.type = BattleEventType::ITEM_USED;
        event.message = playerLabel + " used " + item.name + "!";
        battleLog.push_back(event);

        BattleEvent itemEffectEvent;
        itemEffectEvent.type = BattleEventType::ITEM_EFFECT;

        bool hasEffectMessage = true;

        switch (item.itemFunction) {
            case ItemFunction::HEAL_HP:
                itemEffectEvent.message =
                    attacker.nickname + " restored " +
                    std::to_string(item.itemFunctionValue) + " HP!";
                break;

            case ItemFunction::HEAL_HP_PERCENT:
                itemEffectEvent.message =
                    attacker.nickname + " restored " +
                    std::to_string(item.itemFunctionValue) +
                    "% of maximum HP!";
                break;

            case ItemFunction::HEAL_STATUS:
                itemEffectEvent.message =
                    playerLabel + " used " + item.name +
                    " to cure a status condition!";
                break;

            case ItemFunction::CATCH_POKEMON:
                itemEffectEvent.message =
                    playerLabel + " attempted to catch " +
                    defender.nickname + "!";
                break;

            case ItemFunction::EVOLVE_POKEMON:
                itemEffectEvent.message =
                    attacker.nickname + " is evolving!";
                break;

            case ItemFunction::REVIVE_POKEMON:
                itemEffectEvent.message =
                    attacker.nickname + " has been revived!";
                break;

            case ItemFunction::RESTORE_PP:
                itemEffectEvent.message =
                    playerLabel + "'s " + attacker.nickname +
                    "'s PP was recovered!";
                break;

            default:
                hasEffectMessage = false;
                break;
        }

        if (hasEffectMessage) {
            battleLog.push_back(itemEffectEvent);
        }
    }
}

void Battle::Player1Turn(
    const Move& move,
    const Item& item,
    double effectiveness,
    bool isMissed,
    bool isCritical,
    bool isFaintedThisTurn
) {
    GenerateTurnEvents(
        player1Party,
        player1ActiveIndex,
        player2Party,
        player2ActiveIndex,
        move,
        item,
        effectiveness,
        isMissed,
        isCritical,
        "Player 1",
        isFaintedThisTurn
    );
}

void Battle::Player2Turn(
    const Move& move,
    const Item& item,
    double effectiveness,
    bool isMissed,
    bool isCritical,
    bool isFaintedThisTurn
) {
    GenerateTurnEvents(
        player2Party,
        player2ActiveIndex,
        player1Party,
        player1ActiveIndex,
        move,
        item,
        effectiveness,
        isMissed,
        isCritical,
        "Player 2",
        isFaintedThisTurn
    );
}
