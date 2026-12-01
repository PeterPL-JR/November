#include "compiler/Compiler.h"

int main(int argc, char* argv[]) {
    if (argc >= 2) {
        std::string command = argv[1];
        if (command == "compile") {
            nov::Compiler compiler;

            for (int i = 2; i < argc; i++) {
                compiler.compile(std::string(argv[i]));
            }
        }
    }
    return 0;
}