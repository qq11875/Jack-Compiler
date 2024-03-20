#ifndef COMPILER_H
#define COMPILER_H

#define TEST_COMPILER  // uncomment to run the compiler autograder

#include "parser.h"
#include "symbols.h"

int InitCompiler();
ParserInfo compile(char* dir_name);
// void PrintError(ParserInfo p);
int StopCompiler();

#endif
