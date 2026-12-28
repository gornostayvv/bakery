#include "bakery/dto.h"
#include "bakery/bread_item.h"
#include "bakery/drink_item.h"
#include "bakery/pastry_item.h"
#include <stdexcept>

namespace {
    void fill_base(ItemDto& dto, const BakeryItem& item) {
        dto.sku = item.sku();
        dto.type = item.type();
        dto.name = item.name();
        dto.price = item.price();
        dto.shelfLifeDays = item.shelfLifeDays();
        dto.unitsAvailable = item.unitsAvailable();
    }

    ItemDto to_dto(const BreadItem& bread) {
        ItemDto dto;
        fill_base(dto, bread);
        dto.flourType = bread.flourType();
        return dto;
    }

    ItemDto to_dto(const PastryItem& pastry) {
        ItemDto dto;
        fill_base(dto, pastry);
        dto.weightGrams = pastry.weightGrams();
        return dto;
    }

    ItemDto to_dto(const DrinkItem& drink) {
        ItemDto dto;
        fill_base(dto, drink);
        dto.volumeMl = drink.volumeMl();
        dto.isHot = drink.isHot();
        return dto;
    }
} // namespace

void to_json(nlohmann::json& j, const ItemDto& d) {
    j = nlohmann::json{
        { "sku", d.sku },
        { "type", d.type },
        { "name", d.name },
        { "price", d.price },
        { "shelfLifeDays", d.shelfLifeDays },
        { "unitsAvailable", d.unitsAvailable }
    };

    if (d.flourType) {
        j["flourType"] = *d.flourType;
    }
    if (d.weightGrams) {
        j["weightGrams"] = *d.weightGrams;
    }
    if (d.volumeMl) {
        j["volumeMl"] = *d.volumeMl;
    }
    if (d.isHot) {
        j["isHot"] = *d.isHot;
    }
}

nlohmann::json to_json(const BakeryItem& item) {
    if (const auto* bread = dynamic_cast<const BreadItem*>(&item)) {
        nlohmann::json j;
        to_json(j, to_dto(*bread));
        return j;
    }
    if (const auto* pastry = dynamic_cast<const PastryItem*>(&item)) {
        nlohmann::json j;
        to_json(j, to_dto(*pastry));
        return j;
    }
    if (const auto* drink = dynamic_cast<const DrinkItem*>(&item)) {
        nlohmann::json j;
        to_json(j, to_dto(*drink));
        return j;
    }
    throw std::invalid_argument("Неизвестный тип позиции");
}