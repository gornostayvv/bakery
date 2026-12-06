#include "bakery/bakery_item.h"
#include <iostream>
#include <stdexcept>
#include <vector>
#include <windows.h>

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::vector<BakeryItem> catalog;
    catalog.emplace_back("BR-01", "Хлеб пшеничный подовый", 2.40, 3, 20);
    catalog.emplace_back("BN-02", "Булочка с изюмом", 1.80, 2, 15);
    catalog.emplace_back("CR-03", "Круассан сливочный", 3.10, 2, 12);
    catalog.emplace_back("VT-04", "Ватрушка с творогом", 2.60, 2, 10);
    catalog.emplace_back("MF-05", "Маффин ягодный", 2.90, 4, 8);

    for (const auto& item : catalog) {
        std::cout << item.describe() << '\n';
    }

    std::cout << "\nСписание 4 шт. позиции BR-01: "
        << (catalog[0].takeUnits(4) ? "успешно" : "недостаточно остатка") << '\n';
    std::cout << "После списания: " << catalog[0].describe() << '\n';

    try {
        BakeryItem invalid("", "Без артикула", 2.0, 2, 5);
    }
    catch (const std::invalid_argument& e) {
        std::cout << "\nОжидаемая ошибка валидации: " << e.what() << '\n';
    }

    return 0;
}