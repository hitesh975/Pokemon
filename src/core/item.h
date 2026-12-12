#pragma once

#include <string>
#include "ItemCategory.h"


enum class ItemID {
    POTION,
    SUPER_POTION,
    HYPER_POTION,
    MAX_POTION,

    ANTIDOTE,
    PARALYZE_HEAL,
    BURN_HEAL,

    POKE_BALL,
    GREAT_BALL,
    ULTRA_BALL,

    ORAN_BERRY,
    SITRUS_BERRY
};

struct Item {
    ItemID id;
    std::string name;
    std::string description;

    ItemCategory category;

    int price;

    ItemFunction itemFunction;
    int itemFunctionValue;
    std::string effectMessage; 
};


inline ItemID stringToItemID(const std::string& IDString) {
    if (IDString == "POTION") return ItemID::POTION;
    if (IDString == "SUPER_POTION") return ItemID::SUPER_POTION;
    if (IDString == "HYPER_POTION") return ItemID::HYPER_POTION;
    if (IDString == "MAX_POTION") return ItemID::MAX_POTION;
    if (IDString == "ANTIDOTE") return ItemID::ANTIDOTE;
    if (IDString == "PARALYZE_HEAL") return ItemID::PARALYZE_HEAL;
    if (IDString == "BURN_HEAL") return ItemID::BURN_HEAL;
    if (IDString == "POKE_BALL") return ItemID::POKE_BALL;
    if (IDString == "GREAT_BALL") return ItemID::GREAT_BALL;
    if (IDString == "ULTRA_BALL") return ItemID::ULTRA_BALL;
    if (IDString == "ORAN_BERRY") return ItemID::ORAN_BERRY;
    if (IDString == "SITRUS_BERRY") return ItemID::SITRUS_BERRY;
    throw std::runtime_error("Unknown item ID: " + IDString);
}

