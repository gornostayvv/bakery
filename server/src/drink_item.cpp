#include "bakery/drink_item.h"
#include <stdexcept>
#include <utility>

DrinkItem::DrinkItem(std::string sku, std::string name, double price,
    int shelfLifeDays, int units, int volumeMl, bool hot)
    : BakeryItem(std::move(sku), std::move(name), price, shelfLifeDays, units),
    volumeMl_(volumeMl),
    hot_(hot) {
    if (volumeMl_ < 50 || volumeMl_ > 2000) {
        throw std::invalid_argument("Объём напитка вне диапазона 50..2000 мл");
    }
}

std::string DrinkItem::describe() const {
    return baseDescription() + ", объём: " + std::to_string(volumeMl_) +
        " мл, " + (hot_ ? "горячий" : "холодный");
}