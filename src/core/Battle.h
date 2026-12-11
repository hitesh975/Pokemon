#pragma once
#include <vector>
using namespace std;
#include "BattleEvent.h"

class Battle {
    public:
        Battle(const std::vector<Pokemon>& player1Party, const std::vector<Pokemon>& player2Party);

        void StartBattle();
        void Player1Turn(Move& move, string item);
        void Player2Turn(Move& move, string item);
        bool IsBattleOver() const;
        const vector<BattleEvent>& GetBattleLog() const;

    private:
        vector<Pokemon>& player1Party;
        vector<Pokemon>& player2Party;
        int player1ActiveIndex;
        int player2ActiveIndex;
        vector<BattleEvent> battleLog;
};