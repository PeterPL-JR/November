#pragma once

#include "TokenType.h"

namespace nov {
    struct Operator {
        struct Arithmetic {
            static inline const Token::OperatorTokenType PLUS      {"+"};
            static inline const Token::OperatorTokenType MINUS     {"-"};
            static inline const Token::OperatorTokenType MULTIPLY  {"*"};
            static inline const Token::OperatorTokenType DIVIDE    {"/"};
            static inline const Token::OperatorTokenType MODULO    {"%"};

            struct Assignment {
                static inline const Token::OperatorTokenType PLUS      {"+="};
                static inline const Token::OperatorTokenType MINUS     {"-="};
                static inline const Token::OperatorTokenType MULTIPLY  {"*="};
                static inline const Token::OperatorTokenType DIVIDE    {"/="};
                static inline const Token::OperatorTokenType MODULO    {"%="};

                static inline const Token::OperatorTokenType PLUS_PLUS      {"++"};
                static inline const Token::OperatorTokenType MINUS_MINUS     {"--"};
            };
        };

        struct Logical {
            static inline const Token::OperatorTokenType OR    {"||"};
            static inline const Token::OperatorTokenType AND   {"&&"};
            static inline const Token::OperatorTokenType NOT   {"!"};
        };

        struct Relational {
            static inline const Token::OperatorTokenType MORE          {">"};
            static inline const Token::OperatorTokenType LESS          {"<"};
            static inline const Token::OperatorTokenType MORE_OR_EQUAL {">="};
            static inline const Token::OperatorTokenType LESS_OR_EQUAL {"<="};
            static inline const Token::OperatorTokenType EQUAL         {"=="};
            static inline const Token::OperatorTokenType NOT_EQUAL     {"!="};
        };

        struct Bitwise {
            static inline const Token::OperatorTokenType OR                    {"|"};
            static inline const Token::OperatorTokenType AND                   {"&"};
            static inline const Token::OperatorTokenType NOT                   {"~"};
            static inline const Token::OperatorTokenType XOR                   {"^"};
            static inline const Token::OperatorTokenType LEFT_SHIFT            {"<<"};
            static inline const Token::OperatorTokenType RIGHT_SHIFT           {">>"};
            static inline const Token::OperatorTokenType UNSIGNED_RIGHT_SHIFT  {">>>"};

            struct Assignment {
                static inline const Token::OperatorTokenType OR                    {"|="};
                static inline const Token::OperatorTokenType AND                   {"&="};
                static inline const Token::OperatorTokenType XOR                   {"^="};
                static inline const Token::OperatorTokenType LEFT_SHIFT            {"<<="};
                static inline const Token::OperatorTokenType RIGHT_SHIFT           {">>="};
                static inline const Token::OperatorTokenType UNSIGNED_RIGHT_SHIFT  {">>>="};
            };
        };

        static inline const Token::OperatorTokenType ASSIGNMENT {"="};
        static inline const Token::OperatorTokenType DOT {"."};
        static inline const Token::OperatorTokenType QUESTION {"?"};
        static inline const Token::OperatorTokenType COLON {":"};
        static inline const Token::OperatorTokenType ELLIPSIS {"..."};
    };
}