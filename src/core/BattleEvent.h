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
    IMMUNITY,
    CRITICAL_HIT,

    // TURN EVENTS
    RAIN,
    SUN,
    SANDSTORM,
    HAIL,
    RAIN_ENDED,
    SUN_ENDED,
    SANDSTORM_ENDED,
    HAIL_ENDED,

    // END TURN
    IS_LEECH_SEED,
    IS_BIND,
    IS_FIRE,
    IS_WHIRLPOOL,
    IS_POISON,
    LEECH_SEED_ENDED,
    BIND_ENDED,
    WHIRLPOOL_ENDED,
    FIRE_ENDED,
    POISON_ENDED,
    SANDSTORM_DAMAGE,
    HAIL_DAMAGE,
    HP_RECOVERY
};

struct BattleEvent {
    BattleEventType type;
    std::string message;
    int value = 0;
};