#pragma once

#include <string>

#include "Lexer.h"

namespace nov {
    class Compiler {
    public:
        Compiler();

        void compile(const std::string& file_name);
    private:
        Lexer lexer;
    };
}