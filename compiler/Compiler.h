#pragma once

#include <string>

#include "token/Keyword.h"
#include "token/Operator.h"
#include "token/Bracket.h"
#include "token/Separator.h"

#include "token/Token.h"

namespace nov {
    class Compiler {
    public:
        Compiler();

        void compile(const std::string& file_name);
    private:
        std::string line;
        std::vector<Token*> tokens;

        void add_token(const Token::Type& type, size_t line_index, size_t char_index);
        void add_string_token(const Token::DynamicTokenType& type, const std::string& str, size_t line_index, size_t char_index);

        void analise_line_part(size_t start_position, size_t end_position, size_t line_index);
        void analise_element(size_t start_position, size_t end_position, size_t line_index);

        [[nodiscard]] size_t leave_whitespaces(size_t start_position, size_t end_position) const;
        [[nodiscard]] size_t find_whitespace(size_t start_position, size_t end_position) const;
        [[nodiscard]] size_t index_of(char c, size_t start_position, size_t end_position) const;
        [[nodiscard]] size_t last_index_of(char c, size_t start_position, size_t end_position) const;

        static bool is(char c, const std::string& characters);
        static bool is_whitespace(char c);
        static bool is_letter(char c);
        static bool is_digit(char c);
        static bool is_identifier_character(char c);
        static bool is_bracket_character(char c);
        static bool is_separator_character(char c);
        static std::string substring(const std::string& str, size_t start_index, size_t end_index);
    };
}