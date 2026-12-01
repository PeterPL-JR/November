#include "Error.h"

#include <iostream>

using namespace nov;

Error::Error(std::string content) : content(std::move(content)) {
}

const std::string& Error::get_content() const {
    return content;
}

SimpleError::SimpleError(std::string content) : Error(std::move(content)) {
}

void SimpleError::show(const std::string &file_path) const {
    std::cerr << "Error: " << content << ": " << file_path << std::endl;
}