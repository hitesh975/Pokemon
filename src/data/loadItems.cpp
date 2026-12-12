#include <nlohmann/json.hpp>
#include <fstream>
#include <stdexcept>
#include <unordered_map>
#include <string>
#include <vector>
#include "item.h"
#include "loadItems.h"
#include "ItemCategory.h"

using json = nlohmann::json;

std::unordered_map<std::string, Item> loadItems(const std::string& filePath) {
    const std::vector<std::string> candidatePaths = {
        filePath,
        "dataset/items.JSON",
        "dataset/items.json"
    };

    std::ifstream file;
    bool opened = false;
    for (const auto& path : candidatePaths) {
        if (path.empty()) continue;
        file.open(path);
        if (file.is_open()) {
            opened = true;
            break;
        }
    }

    if (!opened) {
        throw std::runtime_error("Could not open Item Dataset file");
    }

    json itemData = json::parse(file);

    std::unordered_map<std::string, Item> items;

    for (const auto& entry: itemData["items"]) {
        Item item;

        item.name = entry["name"].get<std::string>();
        item.description = entry["description"].get<std::string>();
        item.price = entry["price"].get<int>();
        item.id = stringToItemID(entry["id"].get<std::string>());
        item.category = stringToItemCategory(entry["category"].get<std::string>());
        item.itemFunction = stringToItemFunction(entry["itemFunction"].get<std::string>());
        item.itemFunctionValue = entry["itemFunctionValue"].get<int>();
        
        items.emplace(entry["id"].get<std::string>(), item);
    }
    return items;
}