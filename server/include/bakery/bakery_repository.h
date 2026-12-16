#pragma once
#include "bakery/bakery_item.h"
#include <memory>
#include <string>
#include <vector>

class IBakeryItemRepository {
public:
    virtual ~IBakeryItemRepository() = default;

    virtual std::vector<const BakeryItem*> findAll() const = 0;
    virtual const BakeryItem* findBySku(const std::string& sku) const = 0;
    virtual BakeryItem* findBySku(const std::string& sku) = 0;
    virtual void save(std::unique_ptr<BakeryItem> item) = 0;
    virtual bool remove(const std::string& sku) = 0;
};