#pragma once

#include <string>

enum class BattleEventType {
    MOVE_USED,
    DAMAGE_DEALT,
    MOVE_MISSED,
    STATUS_APPLIED,
    POKEMON_FAINTED,
    POKEMON_SWITCHED
};

struct BattleEvent {
    BattleEventType type;
    std::string message;
    int value = 0;
};