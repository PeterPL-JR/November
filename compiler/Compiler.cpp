#include "Compiler.h"

#include <fstream>
#include <iostream>

#include "error/SyntaxError.h"

using namespace nov;

Compiler::Compiler() {
    Token::init();
}

void Compiler::compile(const std::string& file_name) {
    std::ifstream file(file_name);
    if (!file.is_open()) {
        Err::FILE_NOT_FOUND_ERROR.show(file_name);
        return;
    }
    lexer.analise(file);
    file.close();

    std::vector<Token*> tokens = lexer.get_tokens();

    size_t prev_line_index = 0;
    for (Token* token : tokens) {
        if (token->get_line_index() != prev_line_index) {
            std::cout << std::endl;
        }
        if (StringToken* string_token = dynamic_cast<StringToken*>(token)) {
            std::cout << string_token->get_string() << " ";
        } else {
            const Token::Type* type = token->get_type();
            std::cout << dynamic_cast<const Token::SyntaxTokenType*>(type)->get_name() << " ";
        }
        prev_line_index = token->get_line_index();
    }
    std::cout << std::endl;
}