#pragma once

#include <vector>
#include <string>

#include "BattleEvent.h"
#include "gameDataBase.h"

class Battle {
public:
    Battle(std::vector<Pokemon>& player1Party,
           std::vector<Pokemon>& player2Party);

    void StartBattle();
    void Player1Turn(Move& move, Item item);
    void Player2Turn(Move& move, Item item);

    bool IsBattleOver() const;
    const std::vector<BattleEvent>& GetBattleLog() const;

private:
    std::vector<Pokemon>& player1Party;
    std::vector<Pokemon>& player2Party;

    int player1ActiveIndex;
    int player2ActiveIndex;

    std::vector<BattleEvent> battleLog;
};