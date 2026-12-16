#include "bakery/bakery_service.h"
#include "bakery/bread_item.h"
#include "bakery/drink_item.h"
#include "bakery/in_memory_bakery_repository.h"
#include "bakery/pastry_item.h"
#include "bakery/log_file.h"
#include "bakery/order_ownership.h"

#include <iostream>
#include <memory>
#include <vector>
#include <algorithm>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {
    void printByRef(const BakeryItem& item) {
        std::cout << "[" << item.type() << "] " << item.describe() << '\n';
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    InMemoryBakeryRepository repo;
    BakeryService service(repo);

    service.add(std::make_unique<BreadItem>(
        "BR-01", "Хлеб пшеничный подовый", 2.40, 3, 20, "пшеничная"));
    service.add(std::make_unique<PastryItem>(
        "BN-02", "Булочка с изюмом", 1.80, 2, 15, 110));
    service.add(std::make_unique<DrinkItem>(
        "DR-01", "Капучино классический", 4.20, 1, 18, 250, true));

    auto items = service.catalogue();
    std::sort(items.begin(), items.end(), [](const BakeryItem* a, const BakeryItem* b) {
        return a->name() < b->name();
        });

    std::cout << "=== Каталог через сервис ===\n";
    for (const auto* item : items) {
        printByRef(*item);
    }

    std::cout << "\n=== Владение (shared_ptr / weak_ptr) и RAII LogFile ===\n";
    LogFile log("bakery.log");
    log.write("Запуск проверки владения в пекарне");

    auto customer = std::make_shared<Customer>("C-1", "Алиса");
    std::cout << "use_count покупателя (только customer): " << customer.use_count() << '\n';

    {
        auto order1 = std::make_shared<Order>("ORD-101", customer, 2);
        customer->attachOrder(order1);
        std::cout << "use_count покупателя (с заказом): " << customer.use_count() << '\n';
        std::cout << "Активных заказов внутри блока: " << customer->activeOrdersCount() << '\n';
        log.write("Создан заказ " + order1->id() + " для " + customer->name());
    }

    std::cout << "use_count покупателя после выхода заказа из блока: " << customer.use_count() << '\n';
    std::cout << "Активных заказов после удаления заказа: " << customer->activeOrdersCount() << '\n';

    customer.reset();
    std::cout << "use_count покупателя после reset(): " << customer.use_count() << '\n';

    return 0;
}