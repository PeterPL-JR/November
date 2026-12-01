#pragma once

#include <string>
#include <vector>

namespace nov {
    class Token {
    public:
        class Type {
        public:
            enum Category {
                KEYWORD, OPERATOR, BRACKET, SEPARATOR, STRING, CHAR, IDENTIFIER
            };
            [[nodiscard]] Category get_category() const;
        protected:
            explicit Type(Category category);
            virtual ~Type() = default;
        private:
            const Category category;
        };

        class SyntaxTokenType;
        class DynamicTokenType;

        struct KeywordTokenType;
        struct OperatorTokenType;

        class SymbolTokenType;
        struct BracketTokenType;
        struct SeparatorTokenType;

        Token(const Type& type, size_t line_index, size_t char_index);
        virtual ~Token() = default;

        [[nodiscard]] const Type* get_type() const;

        [[nodiscard]] size_t get_line_index() const;
        [[nodiscard]] size_t get_char_index() const;

        [[nodiscard]] bool is(Type::Category category) const;
        [[nodiscard]] bool is(const Type& type) const;

        static void init();

        static const SyntaxTokenType* find_keyword(const std::string &str, size_t start_position, size_t end_position);
        static const SyntaxTokenType* find_operator(const std::string &str, size_t start_position, size_t end_position);
        static const BracketTokenType* find_bracket(char c);
        static bool is_separator(char c, const SeparatorTokenType& separator);

        static const DynamicTokenType STRING_TYPE, CHAR_TYPE, IDENTIFIER_TYPE;
    private:
        const Type* type;
        size_t line_index, char_index;

        static std::vector<SyntaxTokenType*> KEYWORDS, OPERATORS;
        static std::vector<BracketTokenType*> BRACKETS;

        static const SyntaxTokenType* find(const std::vector<SyntaxTokenType*>& vector, const std::string &str, size_t start_position, size_t end_position);
    };

    class StringToken : public Token {
    public:
        StringToken(const DynamicTokenType& type, std::string str, size_t line_index, size_t char_index);

        [[nodiscard]] std::string get_string() const;
    private:
        const std::string str;
    };
}