#pragma once
#include <memory>
#include <string>
#include <utility>
#include <vector>

class Order;

class Customer {
public:
    explicit Customer(std::string id, std::string name)
        : id_(std::move(id)), name_(std::move(name)) {}

    const std::string& id() const noexcept { return id_; }
    const std::string& name() const noexcept { return name_; }

    void attachOrder(const std::shared_ptr<Order>& order) {
        orders_.push_back(order);
    }

    std::size_t activeOrdersCount() const {
        std::size_t count = 0;
        for (const auto& weakOrder : orders_) {
            if (!weakOrder.expired()) {
                ++count;
            }
        }
        return count;
    }

private:
    std::string id_;
    std::string name_;
    std::vector<std::weak_ptr<Order>> orders_;
};

class Order {
public:
    Order(std::string id, std::shared_ptr<Customer> customer, int quantity)
        : id_(std::move(id)), customer_(std::move(customer)), quantity_(quantity) {}

    const std::string& id() const noexcept { return id_; }
    int quantity() const noexcept { return quantity_; }
    std::shared_ptr<Customer> customer() const { return customer_; }

private:
    std::string id_;
    std::shared_ptr<Customer> customer_;
    int quantity_ = 1;
};