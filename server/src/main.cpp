#include "bakery/bakery_item.h"
#include "bakery/bread_item.h"
#include "bakery/drink_item.h"
#include "bakery/pastry_item.h"
#include <algorithm>
#include <iostream>
#include <memory>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

    void printByRef(const BakeryItem& item) {
        std::cout << "[" << item.type() << "] " << item.describe() << '\n';
    }

    // Для абстрактного BakeryItem параметр по значению не скомпилируется (C2259):
    // void printByValue(BakeryItem item);

} // namespace

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    std::vector<std::unique_ptr<BakeryItem>> catalog;
    catalog.push_back(std::make_unique<BreadItem>(
        "BR-01", "Хлеб пшеничный подовый", 2.40, 3, 20, "пшеничная"));
    catalog.push_back(std::make_unique<PastryItem>(
        "BN-02", "Булочка с изюмом", 1.80, 2, 15, 110));
    catalog.push_back(std::make_unique<DrinkItem>(
        "DR-01", "Капучино классический", 4.20, 1, 18, 250, true));

    std::sort(catalog.begin(), catalog.end(), [](const auto& a, const auto& b) {
        return a->name() < b->name();
        });

    for (const auto& item : catalog) {
        printByRef(*item);
    }

    return 0;
}