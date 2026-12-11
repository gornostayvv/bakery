#pragma once
#include <string>
#include <utility>

class BakeryItem {
public:
    virtual ~BakeryItem() = default;

    virtual std::string type() const = 0;     // bread | pastry | drink
    virtual std::string describe() const = 0;

    const std::string& sku()  const noexcept { return sku_; }
    const std::string& name() const noexcept { return name_; }
    double price()            const noexcept { return price_; }
    int shelfLifeDays()       const noexcept { return shelfLifeDays_; }
    int unitsTotal()          const noexcept { return unitsTotal_; }
    int unitsAvailable()      const noexcept { return unitsAvailable_; }

    bool takeUnits(int count);
    void returnUnits(int count);

protected:
    BakeryItem(std::string sku, std::string name, double price,
        int shelfLifeDays, int units);
    std::string baseDescription() const;

private:
    void validate() const;

    std::string sku_;
    std::string name_;
    double price_ = 0.0;
    int shelfLifeDays_ = 0;
    int unitsTotal_ = 0;
    int unitsAvailable_ = 0;
};