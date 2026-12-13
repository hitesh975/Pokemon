#pragma once

#include <string>

enum class BattleEventType {
    MOVE_USED,
    DAMAGE_DEALT,
    MOVE_MISSED,
    STATUS_APPLIED,
    POKEMON_FAINTED,
    POKEMON_SWITCHED,
    BATTLE_STARTED,
    BATTLE_ENDED,
    ITEM_USED,
    FOLLOW_UP_ANNOUNCEMENT,
    ITEM_EFFECT,
    TYPE_EFFECTIVENESS,
    CRITICAL_HIT
};

struct BattleEvent {
    BattleEventType type;
    std::string message;
    int value = 0;
};