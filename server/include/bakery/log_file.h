#pragma once
#include <fstream>
#include <stdexcept>
#include <string>

class LogFile {
public:
    explicit LogFile(const std::string& path) : out_(path, std::ios::app) {
        if (!out_) {
            throw std::runtime_error("Не удалось открыть файл журнала: " + path);
        }
    }

    ~LogFile() = default;

    LogFile(const LogFile&) = delete;
    LogFile& operator=(const LogFile&) = delete;

    LogFile(LogFile&&) noexcept = default;
    LogFile& operator=(LogFile&&) noexcept = default;

    void write(const std::string& line) {
        out_ << line << '\n';
    }

private:
    std::ofstream out_;
};