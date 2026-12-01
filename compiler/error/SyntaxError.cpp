#include "SyntaxError.h"

#include <iostream>

using namespace nov;

SyntaxError::SyntaxError(std::string content) : Error(std::move(content)) {
}

void SyntaxError::show(const std::string& line, size_t line_index, size_t character_index) const {
    std::cerr << line << std::endl;
    std::cerr << std::string(character_index, ' ') << '^' << std::endl;
    std::cerr << "Error: " << content << " (line " + std::to_string(line_index + 1) + ", character " + std::to_string(character_index + 1) + ")" << std::endl << std::endl;
}