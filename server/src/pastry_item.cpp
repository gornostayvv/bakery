#include "bakery/pastry_item.h"
#include <stdexcept>
#include <utility>

PastryItem::PastryItem(std::string sku, std::string name, double price,
    int shelfLifeDays, int units, int weightGrams)
    : BakeryItem(std::move(sku), std::move(name), price, shelfLifeDays, units),
    weightGrams_(weightGrams) {
    if (weightGrams_ < 10 || weightGrams_ > 2000) {
        throw std::invalid_argument("Вес выпечки вне диапазона 10..2000 г");
    }
}

std::string PastryItem::describe() const {
    return baseDescription() + ", вес: " + std::to_string(weightGrams_) + " г";
}