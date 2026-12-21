#pragma once
#include <concepts>
#include <cstddef>
#include <map>
#include <string>
#include <utility>
#include <vector>

template <class T>
concept HasSku = requires(const T & value) {
    { value.sku() } -> std::convertible_to<std::string>;
};

template <HasSku T>
class Repository {
public:
    void save(T item) {
        const std::string key = item.sku();
        data_.insert_or_assign(key, std::move(item));
    }

    const T* find(const std::string& sku) const noexcept {
        const auto it = data_.find(sku);
        return it == data_.end() ? nullptr : &it->second;
    }

    std::vector<T> all() const {
        std::vector<T> result;
        result.reserve(data_.size());
        for (const auto& entry : data_) {
            result.push_back(entry.second);
        }
        return result;
    }

    std::size_t size() const noexcept {
        return data_.size();
    }

private:
    std::map<std::string, T> data_;
};