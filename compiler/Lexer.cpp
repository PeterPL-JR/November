#include "Lexer.h"

#include "../library/String.h"
#include "../library/Symbol.h"
#include "error/SyntaxError.h"

using namespace nov;

void Lexer::analise(std::ifstream &file) {
    int line_index = 0;
    while (std::getline(file, line)) {
        size_t char_index = 0;

        size_t analise_begin = char_index;
        size_t str_begin = std::string::npos;

        bool is_string = false;
        bool is_char = false;

        for (size_t i = char_index; i < line.length(); i++) {
            char c = line[i];
            if (c == '\"') {
                if (is_string) {
                    if (line[i - 1] != '\\') {
                        add_string_token(Token::STRING_TYPE, String::substring(line, str_begin, i + 1), line_index, str_begin);
                        is_string = false;
                        analise_begin = i + 1;
                    }
                } else if (!is_char) {
                    is_string = true;
                    str_begin = i;
                    analise_line_part(analise_begin, str_begin, line_index);
                }
            } else if (c == '\'') {
                if (is_char) {
                    if (line[i - 1] != '\\') {
                        add_string_token(Token::CHAR_TYPE, String::substring(line, str_begin, i + 1), line_index, str_begin);
                        is_char = false;
                        analise_begin = i + 1;
                    }
                } else if (!is_string) {
                    is_char = true;
                    str_begin = i;
                    analise_line_part(analise_begin, str_begin, line_index);
                }
            }
        }
        analise_line_part(analise_begin, line.length(), line_index);
        line_index++;
    }
}

std::vector<Token*> Lexer::get_tokens() const {
    return tokens;
}

void Lexer::add_token(const Token::Type& type, size_t line_index, size_t char_index) {
    tokens.push_back(new Token(type, line_index, char_index));
}

void Lexer::add_string_token(const Token::DynamicTokenType& type, const std::string &str, size_t line_index, size_t char_index) {
    tokens.push_back(new StringToken(type, str, line_index, char_index));
}

void Lexer::analise_line_part(size_t start_position, size_t end_position, size_t line_index) {
    if (start_position == end_position) return;
    size_t char_index = String::leave_whitespaces(line, start_position, end_position);

    while (char_index < end_position) {
        size_t next_space = String::find_whitespace(line, char_index, end_position);
        analise_element(char_index, next_space, line_index);
        char_index = String::leave_whitespaces(line, next_space, end_position);
    }
}

void Lexer::analise_element(size_t start_position, size_t end_position, size_t line_index) {
    size_t i = start_position;
    while (i < end_position) {
        if (Token::is_separator(line[i], Separator::NEW_COMMAND)) {
            add_token(Separator::NEW_COMMAND, line_index, i);
            i++;
            continue;
        }
        if (Token::is_separator(line[i], Separator::COMMA)) {
            add_token(Separator::COMMA, line_index, i);
            i++;
            continue;
        }

        const Token::Type* bracket = Token::find_bracket(line[i]);
        if (bracket != nullptr) {
            add_token(*bracket, line_index, i);
            i++;
            continue;
        }

        size_t j = i;
        while (j < end_position && Symbol::is_identifier_character(line[j])) {
            j++;
        }
        if (j != i) {
            const Token::Type* identifier = Token::find_keyword(line, i, j);
            if (identifier != nullptr) {
                add_token(*identifier, line_index, i);
            } else {
                add_string_token(Token::IDENTIFIER_TYPE, String::substring(line, i, j), line_index, i);
            }
            i = j;
        } else {
            while (j < end_position && !(Symbol::is_identifier_character(line[j]) || Symbol::is_bracket_character(line[j]) || Symbol::is_separator_character(line[j]))) {
                j++;
            }
            bool success = false;
            size_t k = j;
            while (k > i) {
                const Token::Type* operator_ = Token::find_operator(line, i, k);
                if (operator_ != nullptr) {
                    add_token(*operator_, line_index, k);
                    success = true;
                    break;
                }
                k--;
            }
            if (success) {
                i = k;
            } else {
                Err::UNEXPECTED_CHARACTER_ERROR.show(line, line_index, i);
                i++;
            }
        }
    }
}