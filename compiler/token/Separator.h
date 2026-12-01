#pragma once

#include "TokenType.h"

namespace nov {
    struct Separator {
        static inline const Token::SeparatorTokenType NEW_COMMAND {';'};
        static inline const Token::SeparatorTokenType COMMA {','};
    };
}