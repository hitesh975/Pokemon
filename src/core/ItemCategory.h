
#pragma once

#include <string>
#include <stdexcept>

enum class ItemCategory {
    ITEMS,
    MEDICINE,
    POKE_BALLS,
    TMS,
    BERRIES,
    KEY_ITEMS
};

inline ItemCategory stringToItemCategory(const std::string& CategoryString) {
    if (CategoryString == "ITEMS") return ItemCategory::ITEMS;
    if (CategoryString == "MEDICINE") return ItemCategory::MEDICINE;
    if (CategoryString == "POKE_BALLS") return ItemCategory::POKE_BALLS;
    if (CategoryString == "TMS") return ItemCategory::TMS;
    if (CategoryString == "BERRIES") return ItemCategory::BERRIES;
    if (CategoryString == "KEY_ITEMS") return ItemCategory::KEY_ITEMS;

    throw std::runtime_error("Unknown item category: " + CategoryString);
}

enum class ItemFunction {
    HEAL_HP,
    HEAL_HP_PERCENT,
    HEAL_STATUS,
    CATCH_POKEMON,
    RESTORE_PP,
    EVOLVE_POKEMON,
    REVIVE_POKEMON
};

inline ItemFunction stringToItemFunction(const std::string& FunctionString) {
    if (FunctionString == "HEAL_HP") return ItemFunction::HEAL_HP;
    if (FunctionString == "HEAL_HP_PERCENT") return ItemFunction::HEAL_HP_PERCENT;
    if (FunctionString == "HEAL_STATUS") return ItemFunction::HEAL_STATUS;
    if (FunctionString == "CATCH_POKEMON") return ItemFunction::CATCH_POKEMON;
    if (FunctionString == "RESTORE_PP") return ItemFunction::RESTORE_PP;
    if (FunctionString == "EVOLVE_POKEMON") return ItemFunction::EVOLVE_POKEMON;
    if (FunctionString == "REVIVE_POKEMON") return ItemFunction::REVIVE_POKEMON;

    throw std::runtime_error("Unknown item function: " + FunctionString);
}
