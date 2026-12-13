#pragma once

#include <vector>
#include <string>

#include "BattleEvent.h"
#include "gameDataBase.h"
#include "item.h"
#include "randomPokemonGenerator.h"

class Battle {
public:
    Battle(std::vector<Pokemon>& player1Party,
           std::vector<Pokemon>& player2Party);

    void StartBattle();
    void Player1Turn(
        const Move& move,
        const Item& item,
        double effectiveness,
        bool isMissed,
        bool isCritical
    );
    void Player2Turn(
        const Move& move,
        const Item& item,
        double effectiveness, 
        bool isMissed, 
        bool isCritical
    );

    bool IsBattleOver() const;
    const std::vector<BattleEvent>& GetBattleLog() const;

private:
    std::vector<Pokemon>& player1Party;
    std::vector<Pokemon>& player2Party;

    int player1ActiveIndex;
    int player2ActiveIndex;

    std::vector<BattleEvent> battleLog;
};