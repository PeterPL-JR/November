#include "compiler/Compiler.h"

int main(int argc, char* argv[]) {
    if (argc >= 2) {
        nov::Compiler compiler;

        for (int i = 1; i < argc; i++) {
            compiler.compile(std::string(argv[i]));
        }
    }
    return 0;
}