#pragma once

#include <string>

struct String {
    [[nodiscard]] static size_t index_of(const std::string& string, char c, size_t start_position, size_t end_position);
    [[nodiscard]] static size_t last_index_of(const std::string& string, char c, size_t start_position, size_t end_position);

    [[nodiscard]] static size_t leave_whitespaces(const std::string& string, size_t start_position, size_t end_position);
    [[nodiscard]] static size_t find_whitespace(const std::string& string, size_t start_position, size_t end_position);

    static std::string substring(const std::string& string, size_t start_index, size_t end_index);
};