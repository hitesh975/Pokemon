#pragma once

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
    if (CategoryString == "BERRIES") return ItemCategory::BERRIES;
    if (CategoryString == "KEY_ITEMS") return ItemCategory::KEY_ITEMS;
}