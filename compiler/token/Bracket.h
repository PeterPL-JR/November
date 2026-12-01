#pragma once

#include "TokenType.h"

namespace nov {
    struct Bracket {
        static inline const Token::BracketTokenType Begin{'{'};
        static inline const Token::BracketTokenType End{'}'};

        struct Round {
            static inline const Token::BracketTokenType Begin{'('};
            static inline const Token::BracketTokenType End{')'};
        };

        struct Square {
            static inline const Token::BracketTokenType Begin{'['};
            static inline const Token::BracketTokenType End{']'};
        };
    };
}