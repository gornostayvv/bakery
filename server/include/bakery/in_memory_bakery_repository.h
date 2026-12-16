#pragma once
#include "bakery/bakery_repository.h"
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>

class InMemoryBakeryRepository final : public IBakeryItemRepository {
public:
    std::vector<const BakeryItem*> findAll() const override {
        std::vector<const BakeryItem*> result;
        result.reserve(items_.size());
        for (const auto& entry : items_) {
            result.push_back(entry.second.get());
        }
        return result;
    }

    const BakeryItem* findBySku(const std::string& sku) const override {
        const auto it = items_.find(sku);
        return it == items_.end() ? nullptr : it->second.get();
    }

    BakeryItem* findBySku(const std::string& sku) override {
        const auto it = items_.find(sku);
        return it == items_.end() ? nullptr : it->second.get();
    }

    void save(std::unique_ptr<BakeryItem> item) override {
        const std::string sku = item->sku();
        items_[sku] = std::move(item);
    }

    bool remove(const std::string& sku) override {
        return items_.erase(sku) > 0;
    }

private:
    std::map<std::string, std::unique_ptr<BakeryItem>> items_;
};