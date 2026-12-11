#pragma once

#include <string>
#include <unordered_map>

#include "item.h"

std::unordered_map<std::string, Item> loadItems(const std::string& filePath);