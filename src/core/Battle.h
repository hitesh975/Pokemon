
#pragma once

#include <vector>
#include <string>

#include "BattleEvent.h"
#include "gameDataBase.h"
#include "item.h"
#include "randomPokemonGenerator.h"
#include "switchReason.h"

class Battle {
public:
    Battle(
        std::vector<Pokemon>& player1Party,
        std::vector<Pokemon>& player2Party
    );

    void StartBattle();

    void Player1Turn(
        const Move& move,
        const Item& item,
        double effectiveness,
        bool isMissed,
        bool isCritical,
        bool isFaintedThisTurn
    );

    void Player2Turn(
        const Move& move,
        const Item& item,
        double effectiveness,
        bool isMissed,
        bool isCritical,
        bool isFaintedThisTurn
    );

    bool IsBattleOver() const;
    const std::vector<BattleEvent>& GetBattleLog() const;

    void Player1Switch(int newIndex, SwitchReason reason);
    void Player2Switch(int newIndex, SwitchReason reason);

private:
    std::vector<Pokemon>& player1Party;
    std::vector<Pokemon>& player2Party;

    int player1ActiveIndex;
    int player2ActiveIndex;

    std::vector<BattleEvent> battleLog;

    void SwitchPokemon(
        std::vector<Pokemon>& party,
        int& activeIndex,
        int newIndex,
        SwitchReason reason
    );

    void GenerateTurnEvents(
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
    );
};
