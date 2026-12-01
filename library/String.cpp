#include "String.h"

#include "Symbol.h"

size_t String::index_of(const std::string& string, char c, size_t start_position, size_t end_position) {
    for (size_t i = start_position; i < end_position; i++) {
        if (string[i] == c) {
            return i;
        }
    }
    return std::string::npos;
}

size_t String::last_index_of(const std::string& string, char c, size_t start_position, size_t end_position) {
    for (size_t j = end_position; j > start_position; j--) {
        size_t i = j - 1;
        if (string[i] == c) {
            return i;
        }
    }
    return std::string::npos;
}

size_t String::leave_whitespaces(const std::string& string, size_t start_position, size_t end_position) {
    size_t position = start_position;
    while (position < end_position && Symbol::is_whitespace(string[position])) {
        position++;
    }
    return position;
}

size_t String::find_whitespace(const std::string& string, size_t start_position, size_t end_position) {
    size_t position = start_position;
    while (position < end_position && !Symbol::is_whitespace(string[position])) {
        position++;
    }
    return position;
}

std::string String::substring(const std::string& str, size_t start_index, size_t end_index) {
    return str.substr(start_index, end_index - start_index);
}