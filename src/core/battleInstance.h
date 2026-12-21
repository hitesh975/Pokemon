#pragma once
#include "randomPokemonGenerator.h"
#include "item.h"
#include <vector>
#include <string>

class battleInstance {
    public:
        battleInstance(
            std::vector<Pokemon>& player1Party,
            std::vector<Pokemon>& player2Party
        );

        void startBattle();

        void player1Turn(
            const Move& move,
            const Item& item
        );

        void player2Turn(
            const Move& move,
            const Item& item
        );

        void player1Switch(int newIndex);
        void player2Switch(int newIndex);

        void isBattleOver();

    
    private:
        std::vector<Pokemon>& player1Party;
        std::vector<Pokemon>& player2Party;

        int player1ActiveIndex;
        int player2ActiveIndex;
        bool battleEnded;
};