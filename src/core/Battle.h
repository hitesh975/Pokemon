
#pragma once

#include <vector>
#include <string>

#include "BattleEvent.h"
#include "gameDataBase.h"
#include "item.h"
#include "randomPokemonGenerator.h"
#include "switchReason.h"
#include "endTurnInfo.h"
#include "turnEvents.h"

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

    void GenerateTurnEvents(const TurnEvents& turnEvents);

    void GenerateEndTurnEvents(
        const std::vector<EndTurnInfo>& endTurnInfo
    );

private:
    std::vector<Pokemon>& player1Party;
    std::vector<Pokemon>& player2Party;

    int player1ActiveIndex;
    int player2ActiveIndex;
    bool battleEnded;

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
    );
};
