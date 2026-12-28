#include "bakery/bakery_error.h"
#include "bakery/bakery_service.h"
#include "bakery/bread_item.h"
#include "bakery/drink_item.h"
#include "bakery/in_memory_bakery_repository.h"
#include "bakery/pastry_item.h"

#include <exception>
#include <iostream>
#include <memory>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {
    void runDemo() {
        InMemoryBakeryRepository repo;
        BakeryService service(repo);

        service.add(std::make_unique<BreadItem>(
            "BR-01", "Хлеб пшеничный подовый", 2.40, 3, 20, "пшеничная"));
        service.add(std::make_unique<PastryItem>(
            "BN-02", "Булочка с изюмом", 1.80, 2, 15, 110));
        service.add(std::make_unique<DrinkItem>(
            "DR-01", "Капучино классический", 4.20, 1, 18, 250, true));

        // 1. Проверка валидации (VALIDATION)
         //service.reserveUnits("BR-01", 0);

        // 2. Проверка отсутствия записи (NOT_FOUND)
        //service.get("BR-99");

        // 3. Проверка конфликта остатков (CONFLICT)
        service.reserveUnits("BN-02", 999);
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    try {
        runDemo();
        return 0;
    }
    catch (const BakeryError& e) {
        std::cerr << '[' << e.code() << "] " << e.what() << '\n';
        return 1;
    }
    catch (const std::exception& e) {
        std::cerr << "[INTERNAL] " << e.what() << '\n';
        return 2;
    }
}