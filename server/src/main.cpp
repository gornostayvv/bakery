#include "bakery/bakery_service.h"
#include "bakery/bread_item.h"
#include "bakery/bread_item_ops.h"
#include "bakery/drink_item.h"
#include "bakery/in_memory_bakery_repository.h"
#include "bakery/pastry_item.h"
#include "bakery/repository.h"

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <exception>
#include <iostream>
#include <memory>
#include <numeric>
#include <ranges>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {
    void printByRef(const BakeryItem& item) {
        std::cout << "[" << item.type() << "] " << item.describe() << '\n';
    }

#ifdef _WIN32
    std::string toLowerUtf8(const std::string& utf8) {
        if (utf8.empty()) {
            return {};
        }

        const int wideLen = MultiByteToWideChar(
            CP_UTF8, 0, utf8.data(), static_cast<int>(utf8.size()), nullptr, 0);
        if (wideLen <= 0) {
            return utf8;
        }

        std::wstring wide(static_cast<std::size_t>(wideLen), L'\0');
        MultiByteToWideChar(
            CP_UTF8, 0, utf8.data(), static_cast<int>(utf8.size()), wide.data(), wideLen);

        CharLowerW(wide.data());

        const int outLen = WideCharToMultiByte(
            CP_UTF8, 0, wide.data(), wideLen, nullptr, 0, nullptr, nullptr);
        if (outLen <= 0) {
            return utf8;
        }

        std::string result(static_cast<std::size_t>(outLen), '\0');
        WideCharToMultiByte(
            CP_UTF8, 0, wide.data(), wideLen, result.data(), outLen, nullptr, nullptr);
        return result;
    }
#else
    std::string toLowerUtf8(std::string s) {
        for (char& ch : s) {
            ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        }
        return s;
    }
#endif

    bool containsCaseInsensitive(const std::string& text, const std::string& query) {
        return toLowerUtf8(text).find(toLowerUtf8(query)) != std::string::npos;
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    try {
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

        std::cout << "=== Каталог через сервис (отсортированный порядок) ===\n";
        for (const auto* item : items) {
            printByRef(*item);
        }

        const std::string searchQuery = "булочка";
        std::cout << "\n=== Поиск по части названия: \"" << searchQuery << "\" ===\n";
        for (const auto* item : items) {
            if (containsCaseInsensitive(item->name(), searchQuery)) {
                printByRef(*item);
            }
        }

        std::cout << "\n=== Шаблонный Repository<T> и concept HasSku ===\n";
        Repository<BreadItem> breadRepo;
        Repository<PastryItem> pastryRepo;
        // Repository<int> invalidRepo; // Ошибка компиляции: int не удовлетворяет концепту HasSku

        BreadItem breadA("BR-01", "Хлеб пшеничный подовый", 2.40, 3, 20, "пшеничная");
        BreadItem breadB("BR-02", "Багет деревенский", 2.10, 2, 10, "пшеничная");
        PastryItem pastryA("BN-02", "Булочка с изюмом", 1.80, 2, 15, 110);

        breadRepo.save(breadA);
        breadRepo.save(breadB);
        pastryRepo.save(pastryA);

        std::cout << "Repository<BreadItem> size: " << breadRepo.size()
            << ", Repository<PastryItem> size: " << pastryRepo.size() << '\n';
        std::cout << "Вывод через operator<<: " << breadA << '\n';
        std::cout << "breadA == breadB: " << (breadA == breadB) << '\n';
        std::cout << "breadA < breadB: " << (breadA < breadB) << '\n';

        std::cout << "\n=== Фильтрация, трансформация и подсчёт (std::ranges + std::accumulate) ===\n";
        auto allBread = breadRepo.all();
        auto availableNames = allBread
            | std::views::filter([](const BreadItem& item) {
            return item.unitsAvailable() > 0;
                })
            | std::views::transform([](const BreadItem& item) {
            return item.name();
                });

        std::cout << "Доступные позиции хлеба:\n";
        for (const auto& title : availableNames) {
            std::cout << " - " << title << '\n';
        }

        const int totalBreadUnits = std::accumulate(
            allBread.begin(),
            allBread.end(),
            0,
            [](int sum, const BreadItem& item) {
                return sum + item.unitsAvailable();
            }
        );
        std::cout << "Всего единиц хлеба: " << totalBreadUnits << '\n';

        return 0;
    }
    catch (const std::exception& ex) {
        std::cerr << "Ошибка выполнения: " << ex.what() << '\n';
        return 1;
    }
}