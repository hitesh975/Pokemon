
#pragma once

#include <stdexcept>
#include <string>
#include <vector>
#include <unordered_map>

enum class MoveCategory {
    PHYSICAL,
    SPECIAL,
    STATUS,
    HEAL,
};

enum class MoveEffect {
    NONE,
    BURN,
    PARALYZE,
    SLEEP,
    FREEZE,
    POISON,
};

enum class VolatileStatus {
    //enemy pokemons
    NONE,
    CONFUSION,
    DROWSY,
    BIND,
    CANT_ESCAPE,
    CURSED,
    EMBARGO,
    ENCORE,
    FLINCH,
    FUTURE_ATTACK,
    IDENTIFIED,
    LEECH_SEED,
    LOCKED_ON,
    MOVE_DISABLED,
    NIGHTMARE,
    TAUNTED,
    LOWER_ATTACK,
    LOWER_SP_DEFENSE,
    LOWER_SPEED,

    //opposite side
    SPIKES,
    STEALTH_ROCK,
    TOXIC_SPIKES,
    STICKY_WEBS,

    //user
    CHARGING,
    CRITICAL_HIT_RATIO_BOOST,
    DESTINY_BOUND,
    ELECTRIC_BOOST,
    FLASH_FIRE,
    INGRAINED,
    LASER_FOCUS,
    MINIMIZED,
    RAMPAGING,
    RECHARGING,
    SEALING_OFF,
    SKY_HIGH,
    STOCKPILING,
    SUBMERGED,
    UNDERGROUND,
    UPROAR,
    HIGH_CRITICAL,

    //user side
    LIGHT_SCREEN,
    AURORA_VEIL,
    REFLECT,
    SAFEGUARD,
    TAILWIND,

    //all pokemon
    FAIRY_LOCKED,
    JAW_LOCK,
    TRICK_ROOM,
    WONDER_ROOM

    //status that dont change til withdrawn
};

// Pokemon types
enum class PokemonType {
    FIRE,
    WATER,
    GRASS,
    ELECTRIC,
    NORMAL,
    FLYING,
    PSYCHIC,
    GROUND,
    ROCK,
    ICE,
    BUG,
    POISON,
    FIGHTING,
    GHOST,
    DRAGON,
    DARK,
    STEEL,
    FAIRY
};

inline MoveCategory stringToMoveCategory(const std::string& categoryStr) {
    if (categoryStr == "PHYSICAL") {
        return MoveCategory::PHYSICAL;
    } else if (categoryStr == "SPECIAL") {
        return MoveCategory::SPECIAL;
    } else if (categoryStr == "STATUS") {
        return MoveCategory::STATUS;
    } else if (categoryStr == "HEAL") {
        return MoveCategory::HEAL;
    }

    throw std::invalid_argument("Invalid move category: " + categoryStr);
}

inline MoveEffect stringToMoveEffect(const std::string& statusStr) {
    if (statusStr == "NONE") return MoveEffect::NONE;
    else if (statusStr == "BURN") return MoveEffect::BURN;
    else if (statusStr == "PARALYZE") return MoveEffect::PARALYZE;
    else if (statusStr == "SLEEP") return MoveEffect::SLEEP;
    else if (statusStr == "POISON") return MoveEffect::POISON;
    else if (statusStr == "FREEZE") return MoveEffect::FREEZE;

    throw std::invalid_argument("Invalid move effect: " + statusStr);
}

inline VolatileStatus stringToVolatileStatus(const std::string& statusStr) {

    static const std::unordered_map<std::string, VolatileStatus> statusMap = {
        {"NONE", VolatileStatus::NONE},
        {"CONFUSION", VolatileStatus::CONFUSION},
        {"DROWSY", VolatileStatus::DROWSY},
        {"BIND", VolatileStatus::BIND},
        {"CANT_ESCAPE", VolatileStatus::CANT_ESCAPE},
        {"CURSED", VolatileStatus::CURSED},
        {"EMBARGO", VolatileStatus::EMBARGO},
        {"ENCORE", VolatileStatus::ENCORE},
        {"FLINCH", VolatileStatus::FLINCH},
        {"FUTURE_ATTACK", VolatileStatus::FUTURE_ATTACK},
        {"IDENTIFIED", VolatileStatus::IDENTIFIED},
        {"LEECH_SEED", VolatileStatus::LEECH_SEED},
        {"LOCKED_ON", VolatileStatus::LOCKED_ON},
        {"MOVE_DISABLED", VolatileStatus::MOVE_DISABLED},
        {"NIGHTMARE", VolatileStatus::NIGHTMARE},
        {"TAUNTED", VolatileStatus::TAUNTED},
        {"LOWER_ATTACK", VolatileStatus::LOWER_ATTACK},
        {"LOWER_SP_DEFENSE", VolatileStatus::LOWER_SP_DEFENSE},
        {"LOWER_SPEED", VolatileStatus::LOWER_SPEED},

        {"SPIKES", VolatileStatus::SPIKES},
        {"STEALTH_ROCK", VolatileStatus::STEALTH_ROCK},
        {"TOXIC_SPIKES", VolatileStatus::TOXIC_SPIKES},
        {"STICKY_WEBS", VolatileStatus::STICKY_WEBS},

        {"CHARGING", VolatileStatus::CHARGING},
        {"CRITICAL_HIT_RATIO_BOOST", VolatileStatus::CRITICAL_HIT_RATIO_BOOST},
        {"DESTINY_BOUND", VolatileStatus::DESTINY_BOUND},
        {"ELECTRIC_BOOST", VolatileStatus::ELECTRIC_BOOST},
        {"FLASH_FIRE", VolatileStatus::FLASH_FIRE},
        {"INGRAINED", VolatileStatus::INGRAINED},
        {"LASER_FOCUS", VolatileStatus::LASER_FOCUS},
        {"MINIMIZED", VolatileStatus::MINIMIZED},
        {"RAMPAGING", VolatileStatus::RAMPAGING},
        {"RECHARGING", VolatileStatus::RECHARGING},
        {"SEALING_OFF", VolatileStatus::SEALING_OFF},
        {"SKY_HIGH", VolatileStatus::SKY_HIGH},
        {"STOCKPILING", VolatileStatus::STOCKPILING},
        {"SUBMERGED", VolatileStatus::SUBMERGED},
        {"UNDERGROUND", VolatileStatus::UNDERGROUND},
        {"UPROAR", VolatileStatus::UPROAR},
        {"HIGH_CRITICAL", VolatileStatus::HIGH_CRITICAL},

        {"LIGHT_SCREEN", VolatileStatus::LIGHT_SCREEN},
        {"AURORA_VIEL", VolatileStatus::AURORA_VEIL},
        {"REFLECT", VolatileStatus::REFLECT},
        {"SAFEGUARD", VolatileStatus::SAFEGUARD},
        {"TAILWIND", VolatileStatus::TAILWIND},

        {"FAIRY_LOCKED", VolatileStatus::FAIRY_LOCKED},
        {"JAW_LOCK", VolatileStatus::JAW_LOCK},
        {"TRICK_ROOM", VolatileStatus::TRICK_ROOM},
        {"WONDER_ROOM", VolatileStatus::WONDER_ROOM}
    };

    auto it = statusMap.find(statusStr);

    if (it != statusMap.end()) {
        return it->second;
    }

    throw std::invalid_argument("Invalid volatile status: " + statusStr);
}

inline PokemonType stringToPokemonType(const std::string& typeStr) {
    if (typeStr == "FIRE") return PokemonType::FIRE;
    else if (typeStr == "WATER") return PokemonType::WATER;
    else if (typeStr == "GRASS") return PokemonType::GRASS;
    else if (typeStr == "ELECTRIC") return PokemonType::ELECTRIC;
    else if (typeStr == "NORMAL") return PokemonType::NORMAL;
    else if (typeStr == "FLYING") return PokemonType::FLYING;
    else if (typeStr == "PSYCHIC") return PokemonType::PSYCHIC;
    else if (typeStr == "GROUND") return PokemonType::GROUND;
    else if (typeStr == "ROCK") return PokemonType::ROCK;
    else if (typeStr == "ICE") return PokemonType::ICE;
    else if (typeStr == "BUG") return PokemonType::BUG;
    else if (typeStr == "POISON") return PokemonType::POISON;
    else if (typeStr == "FIGHTING") return PokemonType::FIGHTING;
    else if (typeStr == "GHOST") return PokemonType::GHOST;
    else if (typeStr == "DRAGON") return PokemonType::DRAGON;
    else if (typeStr == "DARK") return PokemonType::DARK;
    else if (typeStr == "STEEL") return PokemonType::STEEL;
    else if (typeStr == "FAIRY") return PokemonType::FAIRY;

    throw std::invalid_argument("Invalid Pokemon type: " + typeStr);
}

//learnable moves by a pokemon specie
struct LearnableMove {
    std::string moveID;
    int level;
};

// Move information
struct Move {
    std::string id;
    std::string name;
    MoveCategory category;
    PokemonType type;

    int power;
    int accuracy;
    int priority;
    int pp;

    int heal;
    MoveEffect effect;
    int effectChance;
    VolatileStatus volatileStatus;
    int volatileStatusChance;

    std::string followUpMessage;
};
