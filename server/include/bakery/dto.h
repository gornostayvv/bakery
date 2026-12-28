#pragma once

#include "bakery/bakery_item.h"
#include <nlohmann/json.hpp>
#include <optional>
#include <string>

struct ItemDto {
    std::string sku;
    std::string type;
    std::string name;
    double price = 0.0;
    int shelfLifeDays = 0;
    int unitsAvailable = 0;

    std::optional<std::string> flourType;
    std::optional<int> weightGrams;
    std::optional<int> volumeMl;
    std::optional<bool> isHot;
};

void to_json(nlohmann::json& j, const ItemDto& d);
nlohmann::json to_json(const BakeryItem& item);