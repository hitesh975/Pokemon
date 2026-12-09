#include <algorithm>
#include <cassert>

#include "battleMechanics.h"

int main() {
    TextBasedBattle battle;

    Pokemon target{};
    target.nickname = "Testmon";
    target.level = 20;
    target.currentHP = 100;
    target.calculatedStats = {100, 50, 40, 45, 40, 35};

    Move burn{};
    burn.effect = MoveEffect::BURN;
    battle.HandleStatusEffects(burn, target, false);
    assert(target.Status == MoveEffect::BURN);
    assert(battle.StatusMessage.find(target.nickname) != std::string::npos);

    Move lowerAttack{};
    lowerAttack.effect = MoveEffect::LOWER_ATTACK;
    battle.HandleStatusEffects(lowerAttack, target, false);
    assert(target.attackStage == -1);
    assert(battle.StatusMessage.find(target.nickname) != std::string::npos);

    target.attackStage = -6;
    battle.HandleStatusEffects(lowerAttack, target, false);
    assert(target.attackStage == -6);
    assert(battle.StatusMessage.find("won't go any lower") != std::string::npos);

    Move confusion{};
    confusion.volatileStatus = VolatileStatus::CONFUSION;
    battle.HandleVolatileStatusEffects(confusion, target);
    assert(target.currentHP == 100);
    assert(target.confusionTurnsRemaining >= 2 && target.confusionTurnsRemaining <= 5);
    assert(std::find(
        target.volatileStatuses.begin(),
        target.volatileStatuses.end(),
        VolatileStatus::CONFUSION
    ) != target.volatileStatuses.end());

    const int confusionTurns = target.confusionTurnsRemaining;
    battle.HandleVolatileStatusEffects(confusion, target);
    assert(target.confusionTurnsRemaining == confusionTurns);

    return 0;
}
