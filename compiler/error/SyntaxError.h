#pragma once

#include "Error.h"

namespace nov {
    class SyntaxError : public Error {
    public:
        explicit SyntaxError(std::string content);

        void show(const std::string& line, size_t line_index, size_t character_index) const;
    };

    namespace Err {
        inline static const SyntaxError UNEXPECTED_CHARACTER_ERROR = SyntaxError("Unexpected character");
    }
}