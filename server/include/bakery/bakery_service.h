#pragma once
#include "bakery/bakery_error.h"
#include "bakery/bakery_repository.h"
#include <memory>
#include <string>
#include <vector>

class BakeryService {
public:
    explicit BakeryService(IBakeryItemRepository& repo) : repo_(repo) {}

    std::vector<const BakeryItem*> catalogue() const {
        return repo_.findAll();
    }

    void add(std::unique_ptr<BakeryItem> item) {
        if (!item) {
            throw ValidationError("item", "Позиция не может быть пустой");
        }
        repo_.save(std::move(item));
    }

    const BakeryItem& get(const std::string& sku) const {
        const auto* item = repo_.findBySku(sku);
        if (!item) {
            throw NotFoundError(sku);
        }
        return *item;
    }

    BakeryItem& getMutable(const std::string& sku) {
        auto* item = repo_.findBySku(sku);
        if (!item) {
            throw NotFoundError(sku);
        }
        return *item;
    }

    void reserveUnits(const std::string& sku, int quantity) {
        if (quantity <= 0) {
            throw ValidationError("quantity", "Количество должно быть больше нуля");
        }

        BakeryItem& item = getMutable(sku);
        if (quantity > item.unitsAvailable()) {
            throw ConflictError("Недостаточно доступных единиц для: " + sku);
        }
    }

private:
    IBakeryItemRepository& repo_;
};