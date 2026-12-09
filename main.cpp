#include <cstdio>
#include <iostream>

#include "ast/DotPrinter.h"
#include "parser.tab.h"

extern FILE* yyout;
extern ProgramNode* programRoot;

int main() {
    yyout = stderr;
    auto* output = std::cout.rdbuf(std::cerr.rdbuf());
    int status = yyparse();
    std::cout.rdbuf(output);

    if (status != 0) return status;

    DotPrinter::Print(programRoot, std::cout);
}
