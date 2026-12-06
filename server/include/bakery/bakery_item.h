#pragma once
#include <string>

class BakeryItem {
public:
    BakeryItem(std::string sku, std::string name, double price,
        int shelfLifeDays, int units);

    const std::string& sku()  const noexcept { return sku_; }
    const std::string& name() const noexcept { return name_; }
    double price()            const noexcept { return price_; }
    int shelfLifeDays()       const noexcept { return shelfLifeDays_; }
    int unitsTotal()          const noexcept { return unitsTotal_; }
    int unitsAvailable()      const noexcept { return unitsAvailable_; }

    bool takeUnits(int count);
    void returnUnits(int count);
    std::string describe() const;

private:
    void validate() const;

    std::string sku_;
    std::string name_;
    double price_ = 0.0;
    int shelfLifeDays_ = 0;
    int unitsTotal_ = 0;
    int unitsAvailable_ = 0;
};