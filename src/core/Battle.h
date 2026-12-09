#pragma once;
#include "damageCalc.h";
#include <vector>;
using namespace std;
#include "BattleEvent.h";

class Battle {
public:
    Battle(std::vector<Pokemon>& player,
           std::vector<Pokemon>& opponent);

    void startBattle();

    void startTurn();
    void executeTurn();
    void endTurn();

    void executeMove();
    void switchPokemon();

    bool isBattleFinished() const;

    std::vector<BattleEvent> getEvents() const;
    void clearEvents();

private:
    std::vector<Pokemon>& playerParty;
    std::vector<Pokemon>& opponentParty;

    int playerActiveIndex;
    int opponentActiveIndex;

    bool battleFinished;

    std::vector<BattleEvent> events;
};