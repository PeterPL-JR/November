#include "Symbol.h"

bool Symbol::is(char c, const std::string &characters) {
    for (int i = 0; i < characters.length(); i++) {
        if (c == characters[i]) {
            return true;
        }
    }
    return false;
}

bool Symbol::is_whitespace(char c) {
    return is(c, WHITESPACES);
}

bool Symbol::is_letter(char c) {
    return is(c, LETTERS);
}

bool Symbol::is_digit(char c) {
    return is(c, DIGITS);
}

bool Symbol::is_identifier_character(char c) {
    return is(c, IDENTIFIER_CHARACTERS);
}

bool Symbol::is_bracket_character(char c) {
    return is(c, BRACKET_CHARACTERS);
}

bool Symbol::is_separator_character(char c) {
    return is(c, SEPARATOR_CHARACTERS);
}