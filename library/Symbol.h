#pragma once

#include <string>

const std::string WHITESPACES = " \t\n\r\v\f";
const std::string UPPERCASE_LETTERS = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const std::string LOWERCASE_LETTERS = "abcdefghijklmnopqrstuvwxyz";
const std::string LETTERS = UPPERCASE_LETTERS + LOWERCASE_LETTERS;
const std::string DIGITS = "0123456789";
const std::string IDENTIFIER_CHARACTERS = LETTERS + DIGITS + "$_";
const std::string BRACKET_CHARACTERS = "{}()[]";
const std::string SEPARATOR_CHARACTERS = ";,";

struct Symbol {
    static bool is(char c, const std::string& characters);
    static bool is_whitespace(char c);
    static bool is_letter(char c);
    static bool is_digit(char c);
    static bool is_identifier_character(char c);
    static bool is_bracket_character(char c);
    static bool is_separator_character(char c);
};