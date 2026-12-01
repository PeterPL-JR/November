#include "Token.h"

#include <algorithm>
#include <iostream>
#include <ostream>

#include "TokenType.h"

using namespace nov;

std::vector<Token::SyntaxTokenType*> Token::KEYWORDS;
std::vector<Token::SyntaxTokenType*> Token::OPERATORS;
std::vector<Token::BracketTokenType*> Token::BRACKETS;

Token::Token(const Type& type, size_t line_index, size_t char_index) :
    type(&type),
    line_index(line_index),
    char_index(char_index) {
}

const Token::Type* Token::get_type() const {
    return type;
}

size_t Token::get_line_index() const {
    return line_index;
}

size_t Token::get_char_index() const {
    return char_index;
}

bool Token::is(Type::Category category) const {
    return type->get_category() == category;
}

bool Token::is(const Type& type) const {
    return this->type == &type;
}

Token::Type::Type(Category category) : category(category) {
}

Token::Type::Category Token::Type::get_category() const {
    return category;
}

void Token::init() {
    std::ranges::sort(KEYWORDS, [](const SyntaxTokenType* x, const SyntaxTokenType* y) {
        return x->get_name().length() < y->get_name().length();
    });
    std::ranges::sort(OPERATORS, [](const SyntaxTokenType* x, const SyntaxTokenType* y) {
        return y->get_name().length() < x->get_name().length();
    });
}

const Token::SyntaxTokenType* Token::find_keyword(const std::string &str, size_t start_position, size_t end_position) {
    return find(KEYWORDS, str, start_position, end_position);
}

const Token::SyntaxTokenType* Token::find_operator(const std::string &str, size_t start_position, size_t end_position) {
    return find(OPERATORS, str, start_position, end_position);
}

const Token::BracketTokenType* Token::find_bracket(char c) {
    for (const BracketTokenType* bracket : BRACKETS) {
        if (bracket->get_symbol() == c) {
            return bracket;
        }
    }
    return nullptr;
}

bool Token::is_separator(char c, const SeparatorTokenType &separator) {
    return c == separator.get_symbol();
}

const Token::SyntaxTokenType* Token::find(const std::vector<SyntaxTokenType *> &vector, const std::string &str, size_t start_position, size_t end_position) {
    size_t length = end_position - start_position;
    for (const SyntaxTokenType* element : vector) {
        if (element->length() != length) continue;

        size_t i = 0;
        while (i < length && (*element)[i] == str[i + start_position]) {
            i++;
        }
        if (i == length) {
            return element;
        }
    }
    return nullptr;
}

StringToken::StringToken(const DynamicTokenType& type, std::string str, size_t line_index, size_t char_index) : Token(type, line_index, char_index), str(std::move(str)) {
}

std::string StringToken::get_string() const {
    return str;
}