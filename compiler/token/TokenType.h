#pragma once

#include "Token.h"

namespace nov {
    class Token::SyntaxTokenType : public Type {
    public:
        explicit SyntaxTokenType(Category category, std::string name);

        [[nodiscard]] std::string get_name() const;
        [[nodiscard]] size_t length() const;

        char operator[](size_t index) const;
    private:
        const std::string name;
    };

    class Token::DynamicTokenType : public Type {
    public:
        explicit DynamicTokenType(Category category);
    };

    struct Token::KeywordTokenType : SyntaxTokenType {
        explicit KeywordTokenType(std::string name);
    };
    struct Token::OperatorTokenType : SyntaxTokenType {
        explicit OperatorTokenType(std::string name);
    };

    class Token::SymbolTokenType : public SyntaxTokenType {
    public:
        explicit SymbolTokenType(Category category, char c);

        [[nodiscard]] char get_symbol() const;
    private:
        char symbol;
    };
    struct Token::BracketTokenType : SymbolTokenType {
        explicit BracketTokenType(char symbol);
    };
    struct Token::SeparatorTokenType : SymbolTokenType {
        explicit SeparatorTokenType(char symbol);
    };
}