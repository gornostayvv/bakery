#pragma once
#include "bakery/bread_item.h"
#include <compare>
#include <ostream>

inline bool operator==(const BreadItem& a, const BreadItem& b) {
    return a.name() == b.name()
        && a.shelfLifeDays() == b.shelfLifeDays()
        && a.sku() == b.sku();
}

inline std::strong_ordering operator<=>(const BreadItem& a, const BreadItem& b) {
    if (const auto cmp = a.name() <=> b.name(); cmp != 0) {
        return cmp;
    }
    if (const auto cmp = a.shelfLifeDays() <=> b.shelfLifeDays(); cmp != 0) {
        return cmp;
    }
    return a.sku() <=> b.sku();
}

inline std::ostream& operator<<(std::ostream& out, const BreadItem& item) {
    return out << item.name()
        << " (" << item.shelfLifeDays() << " дн., мука: " << item.flourType()
        << ", sku: " << item.sku() << ")";
}