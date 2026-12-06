#include "bakery/bakery_item.h"
#include <stdexcept>
#include <utility>
#include <iomanip>
#include <sstream>

BakeryItem::BakeryItem(std::string sku, std::string name, double price,
    int shelfLifeDays, int units)
    : sku_(std::move(sku)),
    name_(std::move(name)),
    price_(price),
    shelfLifeDays_(shelfLifeDays),
    unitsTotal_(units),
    unitsAvailable_(units) {
    validate();
}

void BakeryItem::validate() const {
    if (sku_.empty()) {
        throw std::invalid_argument("Артикул изделия не задан");
    }
    if (name_.empty()) {
        throw std::invalid_argument("Название изделия не задано");
    }
    if (price_ <= 0.0) {
        throw std::invalid_argument("Цена должна быть больше нуля");
    }
    if (shelfLifeDays_ < 1 || shelfLifeDays_ > 365) {
        throw std::invalid_argument("Срок годности вне диапазона 1..365 дней");
    }
    if (unitsTotal_ < 1) {
        throw std::invalid_argument("Количество в партии должно быть не меньше 1");
    }
}

bool BakeryItem::takeUnits(int count) {
    if (count < 1 || unitsAvailable_ < count) {
        return false;
    }
    unitsAvailable_ -= count;
    return true;
}

void BakeryItem::returnUnits(int count) {
    if (count < 1) {
        throw std::invalid_argument("Количество возврата должно быть не меньше 1");
    }
    if (unitsAvailable_ + count > unitsTotal_) {
        throw std::logic_error("Возврат превышает размер партии");
    }
    unitsAvailable_ += count;
}

std::string BakeryItem::describe() const {
    std::ostringstream priceStream;
    priceStream << std::fixed << std::setprecision(2) << price_;

    return "[" + sku_ + "] " + name_ + " — " + priceStream.str() +
        ", срок годности: " + std::to_string(shelfLifeDays_) +
        " дн., доступно: " + std::to_string(unitsAvailable_) +
        " из " + std::to_string(unitsTotal_);
}