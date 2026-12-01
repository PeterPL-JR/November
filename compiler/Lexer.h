#pragma once

#include <fstream>
#include <vector>

#include "token/token_types.h"

#include "token/Token.h"

namespace nov {
    class Lexer {
    public:
        Lexer() = default;

        void analise(std::ifstream& file);

        [[nodiscard]] std::vector<Token*> get_tokens() const;
    private:
        std::string line;
        std::vector<Token*> tokens;

        void add_token(const Token::Type& type, size_t line_index, size_t char_index);
        void add_string_token(const Token::DynamicTokenType& type, const std::string& str, size_t line_index, size_t char_index);

        void analise_line_part(size_t start_position, size_t end_position, size_t line_index);
        void analise_element(size_t start_position, size_t end_position, size_t line_index);
    };
}
