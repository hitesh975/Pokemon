
#include "Battle.h"
#include "BattleEvent.h"
#include "item.h"
#include <algorithm>
#include <iterator>
#include <stdexcept>
#include <string>

void Battle::SwitchPokemon(
    std::vector<Pokemon>& party,
    int& activeIndex,
    int newIndex,
    SwitchReason reason
) {
    if (activeIndex < 0 ||
        static_cast<std::size_t>(activeIndex) >= party.size()) {
        throw std::out_of_range("Invalid active Pokémon index.");
    }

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

        default:
            throw std::invalid_argument("Invalid switch reason.");
    }

    battleLog.push_back(event);

    activeIndex = newIndex;
}

void Battle::Player1Switch(int newIndex, SwitchReason reason) {
    if (battleEnded) {
        throw std::logic_error("Cannot switch after the battle has ended.");
    }
    SwitchPokemon(player1Party, player1ActiveIndex, newIndex, reason);
}

void Battle::Player2Switch(int newIndex, SwitchReason reason) {
    if (battleEnded) {
        throw std::logic_error("Cannot switch after the battle has ended.");
    }
    SwitchPokemon(player2Party, player2ActiveIndex, newIndex, reason);
}

Battle::Battle(
    std::vector<Pokemon>& player1Party,
    std::vector<Pokemon>& player2Party
)
    : player1Party(player1Party),
      player2Party(player2Party),
      player1ActiveIndex(0),
      player2ActiveIndex(0),
      battleEnded(false)
{}

void Battle::StartBattle() {
    if (player1Party.empty() || player2Party.empty()) {
        throw std::invalid_argument("Cannot start a battle with an empty party.");
    }

    const auto findFirstLivingPokemon =
        [](const std::vector<Pokemon>& party)
        -> std::vector<Pokemon>::const_iterator {
        return std::find_if(
            party.begin(),
            party.end(),
            [](const Pokemon& pokemon) {
                return pokemon.currentHP > 0;
            }
        );
    };

    const auto player1Active = findFirstLivingPokemon(player1Party);
    const auto player2Active = findFirstLivingPokemon(player2Party);

    if (player1Active == player1Party.end() ||
        player2Active == player2Party.end()) {
        throw std::invalid_argument(
            "Cannot start a battle without a living Pokémon."
        );
    }

    const int newPlayer1ActiveIndex =
        static_cast<int>(std::distance(player1Party.cbegin(), player1Active));
    const int newPlayer2ActiveIndex =
        static_cast<int>(std::distance(player2Party.cbegin(), player2Active));

    battleLog.clear();
    player1ActiveIndex = newPlayer1ActiveIndex;
    player2ActiveIndex = newPlayer2ActiveIndex;
    battleEnded = false;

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
    std::vector<Pokemon>& defenderParty,
    int& defenderActiveIndex,
    const Move& move,
    const Item& item,
    double effectiveness,
    bool isMissed,
    bool isCritical,
    const std::string& playerLabel,
    const std::string& winnerLabel,
    bool isFaintedThisTurn
) {
    if (battleEnded) {
        throw std::logic_error("Cannot take a turn after the battle has ended.");
    }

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
            if (move.heal > 0) {
                BattleEvent healEvent;
                healEvent.type = BattleEventType::HP_RECOVERY;
                healEvent.message = attacker.nickname + "recovered HP!";
            }
            if (effectiveness != 1.0) {
                BattleEvent typeEffectEvent;

                if (effectiveness == 0.0) {
                    typeEffectEvent.type = BattleEventType::IMMUNITY;
                    typeEffectEvent.message = "The opposing Pokémon is immune!";
                }
                else if (effectiveness > 1.0) {
                    typeEffectEvent.type = BattleEventType::TYPE_EFFECTIVENESS;
                    typeEffectEvent.message = "It's super effective!";
                }
                else {
                    typeEffectEvent.type = BattleEventType::TYPE_EFFECTIVENESS;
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

            if (effectiveness != 0.0 && !move.followUpMessage.empty()) {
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

                const auto replacement = std::find_if(
                    defenderParty.begin(),
                    defenderParty.end(),
                    [](const Pokemon& pokemon) {
                        return pokemon.currentHP > 0;
                    }
                );

                if (replacement != defenderParty.end()) {
                    defenderActiveIndex = static_cast<int>(
                        std::distance(defenderParty.begin(), replacement)
                    );

                    BattleEvent replacementEvent;
                    replacementEvent.type = BattleEventType::POKEMON_SWITCHED;
                    replacementEvent.message =
                        "Go, " + replacement->nickname + "!";
                    battleLog.push_back(replacementEvent);
                } else {
                    BattleEvent battleEndedEvent;
                    battleEndedEvent.type = BattleEventType::BATTLE_ENDED;
                    battleEndedEvent.message = winnerLabel + " wins!";
                    battleLog.push_back(battleEndedEvent);
                    battleEnded = true;
                }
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
        "Player 2",
        isFaintedThisTurn
    );
}

bool Battle::IsBattleOver() const {
    const auto hasLivingPokemon = [](const std::vector<Pokemon>& party) {
        return std::any_of(
            party.begin(),
            party.end(),
            [](const Pokemon& pokemon) {
                return pokemon.currentHP > 0;
            }
        );
    };

    return battleEnded ||
        !hasLivingPokemon(player1Party) ||
        !hasLivingPokemon(player2Party);
}

const std::vector<BattleEvent>& Battle::GetBattleLog() const {
    return battleLog;
}

void Battle::GenerateTurnEvents(const TurnEvents& turnEvents) {
    if (battleEnded) {
        throw std::logic_error(
            "Cannot generate turn events after the battle has ended."
        );
    }

    for (const TurnEventType turnEvent : turnEvents.weatherEvents) {
        BattleEvent event;

        switch (turnEvent) {
            case TurnEventType::RAIN_STARTED:
                event.type = BattleEventType::RAIN;
                event.message = "It's raining!";
                break;
            case TurnEventType::RAIN_ENDED:
                event.type = BattleEventType::RAIN_ENDED;
                event.message = "The rain stopped!";
                break;
            case TurnEventType::SUN_STARTED:
                event.type = BattleEventType::SUN;
                event.message = "It's sunny!";
                break;
            case TurnEventType::SUN_ENDED:
                event.type = BattleEventType::SUN_ENDED;
                event.message = "The sunlight faded!";
                break;
            case TurnEventType::SANDSTORM_STARTED:
                event.type = BattleEventType::SANDSTORM;
                event.message = "A sandstorm is raging!";
                break;
            case TurnEventType::SANDSTORM_ENDED:
                event.type = BattleEventType::SANDSTORM_ENDED;
                event.message = "The sandstorm subsided!";
                break;
            case TurnEventType::HAIL_STARTED:
                event.type = BattleEventType::HAIL;
                event.message = "Hail is falling!";
                break;
            case TurnEventType::HAIL_ENDED:
                event.type = BattleEventType::HAIL_ENDED;
                event.message = "The hail stopped!";
                break;
            default:
                throw std::invalid_argument(
                    "Invalid turn event type."
                );
        }

        battleLog.push_back(event);
    }
}

void Battle::GenerateEndTurnEvents(
    const std::vector<EndTurnInfo>& endTurnInfo
) {
    if (battleEnded) {
        throw std::logic_error(
            "Cannot generate end-turn events after the battle has ended."
        );
    }

    if (endTurnInfo.empty()) {
        return;
    }

    const auto hasLivingPokemon = [](const std::vector<Pokemon>& party) {
        return std::any_of(
            party.begin(),
            party.end(),
            [](const Pokemon& pokemon) {
                return pokemon.currentHP > 0;
            }
        );
    };

    if (!hasLivingPokemon(player1Party) &&
        !hasLivingPokemon(player2Party)) {
        throw std::logic_error(
            "Cannot determine a winner after simultaneous elimination."
        );
    }

    const auto findPokemonLocation =
        [this](const Pokemon* pokemon)
        -> std::pair<std::vector<Pokemon>*, int*> {
        for (std::size_t index = 0; index < player1Party.size(); ++index) {
            if (&player1Party[index] == pokemon) {
                return {&player1Party, &player1ActiveIndex};
            }
        }

        for (std::size_t index = 0; index < player2Party.size(); ++index) {
            if (&player2Party[index] == pokemon) {
                return {&player2Party, &player2ActiveIndex};
            }
        }

        return {nullptr, nullptr};
    };

    for (const auto& info : endTurnInfo) {
        for (const PokemonEndTurnEffect& pokemonEffect : info.pokemonEffects) {
            if (pokemonEffect.pokemon == nullptr) {
                throw std::invalid_argument(
                    "End-turn effect references a null Pokémon."
                );
            }

            if (findPokemonLocation(pokemonEffect.pokemon).first == nullptr) {
                throw std::invalid_argument(
                    "End-turn effect references a Pokémon outside the battle."
                );
            }

            switch (pokemonEffect.type) {
                case EndTurnEffectType::LEECH_SEED:
                case EndTurnEffectType::BIND:
                case EndTurnEffectType::WHIRLPOOL:
                case EndTurnEffectType::FIRE_DAMAGE:
                case EndTurnEffectType::POISON_DAMAGE:
                case EndTurnEffectType::SANDSTORM_DAMAGE:
                case EndTurnEffectType::HAIL_DAMAGE:
                case EndTurnEffectType::LEECH_SEED_ENDED:
                case EndTurnEffectType::BIND_ENDED:
                case EndTurnEffectType::WHIRLPOOL_ENDED:
                case EndTurnEffectType::FIRE_ENDED:
                case EndTurnEffectType::POISON_ENDED:
                case EndTurnEffectType::HP_RECOVERY:
                    break;
                default:
                    throw std::invalid_argument(
                        "Invalid end-turn effect type."
                    );
            }
        }
    }

    std::vector<const Pokemon*> faintedPokemons;

    for (const auto& info : endTurnInfo) {
        for (const PokemonEndTurnEffect& pokemonEffect : info.pokemonEffects) {
            BattleEvent event;
            event.value = pokemonEffect.value;

            switch (pokemonEffect.type) {
                case EndTurnEffectType::LEECH_SEED:
                    event.type = BattleEventType::IS_LEECH_SEED;
                    event.message =
                        "Leech Seed is draining " +
                        pokemonEffect.pokemon->nickname + "'s HP!";
                    break;
                case EndTurnEffectType::BIND:
                    event.type = BattleEventType::IS_BIND;
                    event.message =
                        pokemonEffect.pokemon->nickname + " is bound!";
                    break;
                case EndTurnEffectType::WHIRLPOOL:
                    event.type = BattleEventType::IS_WHIRLPOOL;
                    event.message =
                        pokemonEffect.pokemon->nickname +
                        " is trapped in a whirlpool!";
                    break;
                case EndTurnEffectType::FIRE_DAMAGE:
                    event.type = BattleEventType::IS_FIRE;
                    event.message =
                        pokemonEffect.pokemon->nickname +
                        " is hurt by burn!";
                    break;
                case EndTurnEffectType::POISON_DAMAGE:
                    event.type = BattleEventType::IS_POISON;
                    event.message =
                        pokemonEffect.pokemon->nickname +
                        " is hurt by poison!";
                    break;
                case EndTurnEffectType::SANDSTORM_DAMAGE:
                    event.type = BattleEventType::SANDSTORM_DAMAGE;
                    event.message =
                        pokemonEffect.pokemon->nickname +
                        " is buffeted by the sandstorm!";
                    break;
                case EndTurnEffectType::HAIL_DAMAGE:
                    event.type = BattleEventType::HAIL_DAMAGE;
                    event.message =
                        pokemonEffect.pokemon->nickname +
                        " is buffeted by hail!";
                    break;
                case EndTurnEffectType::LEECH_SEED_ENDED:
                    event.type = BattleEventType::LEECH_SEED_ENDED;
                    event.message =
                        pokemonEffect.pokemon->nickname +
                        "'s Leech Seed ended!";
                    break;
                case EndTurnEffectType::BIND_ENDED:
                    event.type = BattleEventType::BIND_ENDED;
                    event.message =
                        pokemonEffect.pokemon->nickname +
                        " is no longer bound!";
                    break;
                case EndTurnEffectType::WHIRLPOOL_ENDED:
                    event.type = BattleEventType::WHIRLPOOL_ENDED;
                    event.message =
                        pokemonEffect.pokemon->nickname +
                        " is no longer trapped in a whirlpool!";
                    break;
                case EndTurnEffectType::FIRE_ENDED:
                    event.type = BattleEventType::FIRE_ENDED;
                    event.message =
                        pokemonEffect.pokemon->nickname +
                        " is no longer burned!";
                    break;
                case EndTurnEffectType::POISON_ENDED:
                    event.type = BattleEventType::POISON_ENDED;
                    event.message =
                        pokemonEffect.pokemon->nickname +
                        " is no longer poisoned!";
                    break;
                case EndTurnEffectType::HP_RECOVERY:
                    event.type = BattleEventType::HP_RECOVERY;
                    event.message =
                        pokemonEffect.pokemon->nickname + " recovered HP!";
                    break;
                default:
                    throw std::invalid_argument(
                        "Invalid end-turn effect type."
                    );
            }

            battleLog.push_back(event);

            if (pokemonEffect.pokemon->currentHP > 0 ||
                std::find(
                    faintedPokemons.begin(),
                    faintedPokemons.end(),
                    pokemonEffect.pokemon
                ) != faintedPokemons.end()) {
                continue;
            }

            faintedPokemons.push_back(pokemonEffect.pokemon);

            BattleEvent faintEvent;
            faintEvent.type = BattleEventType::POKEMON_FAINTED;
            faintEvent.message =
                pokemonEffect.pokemon->nickname + " fainted!";
            battleLog.push_back(faintEvent);

            const auto [party, activeIndex] =
                findPokemonLocation(pokemonEffect.pokemon);
            const auto faintedPokemon = std::find_if(
                party->begin(),
                party->end(),
                [pokemon = pokemonEffect.pokemon](const Pokemon& candidate) {
                    return &candidate == pokemon;
                }
            );
            const int faintedIndex = static_cast<int>(
                std::distance(party->begin(), faintedPokemon)
            );

            if (!hasLivingPokemon(*party)) {
                const bool player1Lost = party == &player1Party;
                BattleEvent battleEndedEvent;
                battleEndedEvent.type = BattleEventType::BATTLE_ENDED;
                battleEndedEvent.message =
                    (player1Lost ? "Player 2" : "Player 1") +
                    std::string(" wins!");
                battleLog.push_back(battleEndedEvent);
                battleEnded = true;
                break;
            }

            if (*activeIndex == faintedIndex) {
                const auto replacement = std::find_if(
                    party->begin(),
                    party->end(),
                    [](const Pokemon& pokemon) {
                        return pokemon.currentHP > 0;
                    }
                );

                *activeIndex = static_cast<int>(
                    std::distance(party->begin(), replacement)
                );

                BattleEvent replacementEvent;
                replacementEvent.type = BattleEventType::POKEMON_SWITCHED;
                replacementEvent.message =
                    "Go, " + replacement->nickname + "!";
                battleLog.push_back(replacementEvent);
            }
        }

        if (battleEnded) {
            break;
        }
    }
}