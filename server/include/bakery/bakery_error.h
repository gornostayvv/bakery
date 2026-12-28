#pragma once

#include <stdexcept>
#include <string>
#include <utility>

class BakeryError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;

    [[nodiscard]] virtual std::string code() const = 0;
};

class ValidationError final : public BakeryError {
public:
    ValidationError(std::string field, const std::string& message)
        : BakeryError(message), field_(std::move(field)) {
    }

    [[nodiscard]] std::string code() const override {
        return "VALIDATION";
    }

    [[nodiscard]] const std::string& field() const noexcept {
        return field_;
    }

private:
    std::string field_;
};

class NotFoundError final : public BakeryError {
public:
    explicit NotFoundError(const std::string& sku)
        : BakeryError("Позиция не найдена: " + sku) {
    }

    [[nodiscard]] std::string code() const override {
        return "NOT_FOUND";
    }
};

class ConflictError final : public BakeryError {
public:
    using BakeryError::BakeryError;

    [[nodiscard]] std::string code() const override {
        return "CONFLICT";
    }
};