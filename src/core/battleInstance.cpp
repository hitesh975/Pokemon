#include "battleInstance.h"

battleInstance::battleInstance(
    std::vector<Pokemon>& player1Party,
    std::vector<Pokemon>& player2Party
) : player1Party(player1Party), player2Party(player2Party) {}

void battleInstance::player1Turn(
    const Move& move, const Item& item
) {
    if (!move.name.empty()) {
        
    }
}