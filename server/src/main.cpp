#include "bakery/bakery_error.h"
#include "bakery/bakery_service.h"
#include "bakery/bread_item.h"
#include "bakery/drink_item.h"
#include "bakery/dto.h"
#include "bakery/in_memory_bakery_repository.h"
#include "bakery/pastry_item.h"

#include <cstdlib>
#include <exception>
#include <httplib.h>
#include <iostream>
#include <memory>
#include <nlohmann/json.hpp>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {
    void seed(BakeryService& service) {
        service.add(std::make_unique<BreadItem>(
            "BR-01", "Хлеб пшеничный подовый", 2.40, 3, 20, "пшеничная"));
        service.add(std::make_unique<PastryItem>(
            "BN-02", "Булочка с изюмом", 1.80, 2, 15, 110));
        service.add(std::make_unique<DrinkItem>(
            "DR-01", "Капучино классический", 4.20, 1, 18, 250, true));
    }

    void send_error(httplib::Response& res,
        int status,
        const std::string& code,
        const std::string& message) {
        res.status = status;
        res.set_content(
            nlohmann::json{ { "code", code },{ "message", message } }.dump(),
            "application/json"
        );
    }
} // namespace

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    InMemoryBakeryRepository repo;
    BakeryService service(repo);
    seed(service);

    httplib::Server server;

    server.Get("/api/items", [&](const httplib::Request&, httplib::Response& res) {
        auto array = nlohmann::json::array();
        for (const auto* item : service.catalogue()) {
            array.push_back(to_json(*item));
        }
        res.set_content(array.dump(), "application/json");
        });

    server.Get(R"(/api/items/([\w-]+))",
        [&](const httplib::Request& req, httplib::Response& res) {
            const std::string sku = req.matches[1];
            const auto body = to_json(service.get(sku));
            res.set_content(body.dump(), "application/json");
        });

    server.set_exception_handler(
        [](const httplib::Request&, httplib::Response& res, std::exception_ptr ep) {
            try {
                std::rethrow_exception(ep);
            }
            catch (const ValidationError& e) {
                send_error(res, 400, "VALIDATION", e.what());
            }
            catch (const nlohmann::json::exception& e) {
                send_error(res, 400, "VALIDATION", e.what());
            }
            catch (const NotFoundError& e) {
                send_error(res, 404, "NOT_FOUND", e.what());
            }
            catch (const ConflictError& e) {
                send_error(res, 409, "CONFLICT", e.what());
            }
            catch (const std::exception& e) {
                send_error(res, 500, "INTERNAL", e.what());
            }
        }
    );

    server.set_default_headers({
        { "Access-Control-Allow-Origin", "*" },
        { "Access-Control-Allow-Headers", "Content-Type" },
        { "Access-Control-Allow-Methods", "GET, POST, PATCH, DELETE, OPTIONS" }
        });

    server.Options(R"(/api/.*)", [](const httplib::Request&, httplib::Response& res) {
        res.status = 204;
        });

    const char* host_env = std::getenv("HOST");
    const std::string host = (host_env && *host_env) ? host_env : "0.0.0.0";

    const char* port_env = std::getenv("PORT");
    int port = 8080;
    if (port_env && *port_env) {
        const int parsed = std::atoi(port_env);
        if (parsed > 0 && parsed <= 65535) {
            port = parsed;
        }
    }

    std::cout << "Server listening on http://" << host << ":" << port << "\n";
    server.listen(host, port);
    return 0;
}