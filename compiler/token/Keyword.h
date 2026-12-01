#pragma once

#include "TokenType.h"

namespace nov {
    struct Keyword {
        static inline const Token::KeywordTokenType FUN{"fun"};
        static inline const Token::KeywordTokenType IMPORT{"import"};

        static inline const Token::KeywordTokenType IF{"if"};
        static inline const Token::KeywordTokenType ELSE{"else"};

        static inline const Token::KeywordTokenType TRUE{"true"};
        static inline const Token::KeywordTokenType FALSE{"false"};

        struct DataType {
            static inline const Token::KeywordTokenType INT{"int"};
            static inline const Token::KeywordTokenType FLOAT{"float"};
            static inline const Token::KeywordTokenType CHAR{"char"};
            static inline const Token::KeywordTokenType BOOL{"bool"};
            static inline const Token::KeywordTokenType STRING{"string"};
        };

        struct Loop {
            static inline const Token::KeywordTokenType WHILE{"while"};
            static inline const Token::KeywordTokenType FOR{"for"};
            static inline const Token::KeywordTokenType DO{"do"};
        };

        struct Class {
            static inline const Token::KeywordTokenType CLASS{"class"};
            static inline const Token::KeywordTokenType NEW{"new"};
            static inline const Token::KeywordTokenType PUBLIC{"public"};
            static inline const Token::KeywordTokenType PRIVATE{"private"};
            static inline const Token::KeywordTokenType PROTECTED{"protected"};
        };

        struct Exception {
            static inline const Token::KeywordTokenType TRY{"try"};
            static inline const Token::KeywordTokenType CATCH{"catch"};
            static inline const Token::KeywordTokenType THROW{"throw"};
        };
    };
}