#include "bakery/bread_item.h"
#include <stdexcept>
#include <utility>

BreadItem::BreadItem(std::string sku, std::string name, double price,
    int shelfLifeDays, int units, std::string flourType)
    : BakeryItem(std::move(sku), std::move(name), price, shelfLifeDays, units),
    flourType_(std::move(flourType)) {
    if (flourType_.empty()) {
        throw std::invalid_argument("Тип муки для хлеба не задан");
    }
}

std::string BreadItem::describe() const {
    return baseDescription() + ", мука: " + flourType_;
}