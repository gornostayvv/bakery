#pragma once
#include "bakery/bakery_item.h"

class PastryItem final : public BakeryItem {
public:
    PastryItem(std::string sku, std::string name, double price,
        int shelfLifeDays, int units, int weightGrams);

    std::string type() const override { return "pastry"; }
    std::string describe() const override;

    int weightGrams() const noexcept { return weightGrams_; }

private:
    int weightGrams_ = 0;
};