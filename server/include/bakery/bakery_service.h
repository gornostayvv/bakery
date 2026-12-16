#pragma once
#include "bakery/bakery_repository.h"
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

class BakeryService {
public:
    explicit BakeryService(IBakeryItemRepository& repo) : repo_(repo) {}

    std::vector<const BakeryItem*> catalogue() const {
        return repo_.findAll();
    }

    void add(std::unique_ptr<BakeryItem> item) {
        repo_.save(std::move(item));
    }

    const BakeryItem& get(const std::string& sku) const {
        const auto* item = repo_.findBySku(sku);
        if (!item) {
            throw std::runtime_error("Позиция не найдена: " + sku);
        }
        return *item;
    }

    BakeryItem& getMutable(const std::string& sku) {
        auto* item = repo_.findBySku(sku);
        if (!item) {
            throw std::runtime_error("Позиция не найдена: " + sku);
        }
        return *item;
    }

private:
    IBakeryItemRepository& repo_;
};