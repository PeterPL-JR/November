#include "TokenType.h"

#include <iostream>

using namespace nov;

const Token::DynamicTokenType Token::STRING_TYPE{Type::Category::STRING};
const Token::DynamicTokenType Token::CHAR_TYPE{Type::Category::CHAR};
const Token::DynamicTokenType Token::IDENTIFIER_TYPE{Type::Category::IDENTIFIER};

Token::SyntaxTokenType::SyntaxTokenType(Category category, std::string name) : Type(category), name(std::move(name)) {
}

std::string Token::SyntaxTokenType::get_name() const {
    return name;
}

size_t Token::SyntaxTokenType::length() const {
    return name.length();
}

char Token::SyntaxTokenType::operator[](size_t index) const {
    return name[index];
}

Token::DynamicTokenType::DynamicTokenType(Category category) : Type(category) {
}

Token::SymbolTokenType::SymbolTokenType(Category category, char symbol) : SyntaxTokenType(category, std::string(1, symbol)), symbol(symbol) {
}

char Token::SymbolTokenType::get_symbol() const {
    return symbol;
}

Token::KeywordTokenType::KeywordTokenType(std::string name) : SyntaxTokenType(KEYWORD, std::move(name)) {
    KEYWORDS.push_back(this);
}
Token::OperatorTokenType::OperatorTokenType(std::string name) : SyntaxTokenType(OPERATOR, std::move(name)) {
    OPERATORS.push_back(this);
}
Token::BracketTokenType::BracketTokenType(char symbol) : SymbolTokenType(BRACKET, symbol) {
    BRACKETS.push_back(this);
}
Token::SeparatorTokenType::SeparatorTokenType(char symbol) : SymbolTokenType(SEPARATOR, symbol) {
}