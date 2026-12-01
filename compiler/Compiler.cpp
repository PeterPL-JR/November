#include "Compiler.h"

#include <fstream>
#include <iostream>

using namespace nov;

const std::string WHITESPACES = " \t\n\r\v\f";
const std::string UPPERCASE_LETTERS = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const std::string LOWERCASE_LETTERS = "abcdefghijklmnopqrstuvwxyz";
const std::string LETTERS = UPPERCASE_LETTERS + LOWERCASE_LETTERS;
const std::string DIGITS = "0123456789";
const std::string IDENTIFIER_CHARACTERS = LETTERS + DIGITS + "$_";
const std::string BRACKET_CHARACTERS = "{}()[]";
const std::string SEPARATOR_CHARACTERS = ";,";

Compiler::Compiler() {
    Token::init();
}

void Compiler::compile(const std::string& file_name) {
    std::ifstream file(file_name);
    if (!file.is_open()) {
        // TODO - error
        std::cout << "Cannot read file " << file_name << std::endl;
        return;
    }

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
                        add_string_token(Token::STRING_TYPE, substring(line, str_begin, i + 1), line_index, str_begin);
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
                        add_string_token(Token::CHAR_TYPE, substring(line, str_begin, i + 1), line_index, str_begin);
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
    file.close();

    size_t prev_line_index = 0;
    for (Token* token : this->tokens) {
        if (token->get_line_index() != prev_line_index) {
            std::cout << std::endl;
        }
        if (StringToken* string_token = dynamic_cast<StringToken*>(token)) {
            std::cout << string_token->get_string() << " ";
        } else {
            const Token::Type* type = token->get_type();
            std::cout << dynamic_cast<const Token::SyntaxTokenType*>(type)->get_name() << " ";
        }
        prev_line_index = token->get_line_index();
    }
    std::cout << std::endl;
}

void Compiler::add_token(const Token::Type& type, size_t line_index, size_t char_index) {
    tokens.push_back(new Token(type, line_index, char_index));
}

void Compiler::add_string_token(const Token::DynamicTokenType& type, const std::string &str, size_t line_index, size_t char_index) {
    tokens.push_back(new StringToken(type, str, line_index, char_index));
}

void Compiler::analise_line_part(size_t start_position, size_t end_position, size_t line_index) {
    if (start_position == end_position) return;
    size_t char_index = leave_whitespaces(start_position, end_position);

    while (char_index < end_position) {
        size_t next_space = find_whitespace(char_index, end_position);
        analise_element(char_index, next_space, line_index);
        char_index = leave_whitespaces(next_space, end_position);
    }
}

void Compiler::analise_element(size_t start_position, size_t end_position, size_t line_index) {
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
        while (j < end_position && is_identifier_character(line[j])) {
            j++;
        }
        if (j != i) {
            const Token::Type* identifier = Token::find_keyword(line, i, j);
            if (identifier != nullptr) {
                add_token(*identifier, line_index, i);
            } else {
                add_string_token(Token::IDENTIFIER_TYPE, substring(line, i, j), line_index, i);
            }
            i = j;
        } else {
            while (j < end_position && !(is_identifier_character(line[j]) || is_bracket_character(line[j]) || is_separator_character(line[j]))) {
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
                // TODO - error
                std::cout << line << std::endl;
                std::cout << std::string(i, ' ') << '^' << std::endl;
                std::cout << "Error: Unexpected character (line " + std::to_string(line_index + 1) + ", character " + std::to_string(i + 1) + ")" << std::endl;
                i++;
            }
        }
    }
}

size_t Compiler::leave_whitespaces(size_t start_position, size_t end_position) const {
    size_t position = start_position;
    while (position < end_position && is_whitespace(line[position])) {
        position++;
    }
    return position;
}

size_t Compiler::find_whitespace(size_t start_position, size_t end_position) const {
    size_t position = start_position;
    while (position < end_position && !is_whitespace(line[position])) {
        position++;
    }
    return position;
}

size_t Compiler::index_of(char c, size_t start_position, size_t end_position) const {
    for (size_t i = start_position; i < end_position; i++) {
        if (line[i] == c) {
            return i;
        }
    }
    return std::string::npos;
}

size_t Compiler::last_index_of(char c, size_t start_position, size_t end_position) const {
    for (size_t j = end_position; j > start_position; j--) {
        size_t i = j - 1;
        if (line[i] == c) {
            return i;
        }
    }
    return std::string::npos;
}

bool Compiler::is(char c, const std::string &characters) {
    for (int i = 0; i < characters.length(); i++) {
        if (c == characters[i]) {
            return true;
        }
    }
    return false;
}

bool Compiler::is_whitespace(char c) {
    return is(c, WHITESPACES);
}

bool Compiler::is_letter(char c) {
    return is(c, LETTERS);
}

bool Compiler::is_digit(char c) {
    return is(c, DIGITS);
}

bool Compiler::is_identifier_character(char c) {
    return is(c, IDENTIFIER_CHARACTERS);
}

bool Compiler::is_bracket_character(char c) {
    return is(c, BRACKET_CHARACTERS);
}

bool Compiler::is_separator_character(char c) {
    return is(c, SEPARATOR_CHARACTERS);
}

std::string Compiler::substring(const std::string& str, size_t start_index, size_t end_index) {
    return str.substr(start_index, end_index - start_index);
}