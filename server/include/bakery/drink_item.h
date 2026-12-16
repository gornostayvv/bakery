#pragma once
#include "bakery/bakery_item.h"

class DrinkItem final : public BakeryItem {
public:
    DrinkItem(std::string sku, std::string name, double price,
        int shelfLifeDays, int units, int volumeMl, bool hot);

    std::string type() const override { return "drink"; }
    std::string describe() const override;

    int volumeMl() const noexcept { return volumeMl_; }
    bool isHot()   const noexcept { return hot_; }

private:
    int volumeMl_ = 0;
    bool hot_ = false;
};