#pragma once
#include "bakery/bakery_item.h"
#include <string>

class BreadItem final : public BakeryItem {
public:
    BreadItem(std::string sku, std::string name, double price,
        int shelfLifeDays, int units, std::string flourType);

    std::string type() const override { return "bread"; }
    std::string describe() const override;

    const std::string& flourType() const noexcept { return flourType_; }

private:
    std::string flourType_;
};