#ifndef SYMBOLS_H
#define SYMBOLS_H

#include "lexer.h"
#include "parser.h"

// define your own types and function prototypes for the symbol table(s) module below



// DataTypes
typedef enum { intType,
               charType,
               booleanType,
               voidType,
               classType } DataTypes;

typedef struct {
    DataTypes type;
    char name[128];
} Type;

// Kind
typedef enum { staticKind,
               fieldKind,
               subroutineType,
               argKind,
               varKind,
               noneKind } Kinds;

// Method token
typedef struct {
    Token tk;
    char className[128];
} MethodToBeChecked;

// Symbol table
typedef struct symbol {
    char name[128];
    char type[128];
    Kinds kind;
    int address;
} symbol;

// methodSymbol table
typedef struct methodSymbol {
    char name[128];  // method name
    symbol symbols[100];
    int ns;  // number of symbols in the method table
} methodSymbol;

// classSymbol table
typedef struct classSymbol {
    char name[128];  // class name
    symbol symbols[100];
    int ns;  // number of symbols in the class table
    methodSymbol methods[100];
    int nm;  // number of methods in the class table
} classSymbol;

char* getSymbolType(char* name, char* methodName, char* className);
void InsertMethodToBeChecked(Token t, char* className);
ParserInfo checkMethodToBeChecked();
void InsertClass(char* name);
void InsertMethod(char* methodName, char* className);
void InsertClassSymbol(char* name, char* type, Kinds kind, char* className);
void InsertMethodSymbol(char* className, char* name, char* type, Kinds kind);
int FindClass(char* name);
int FindMethod(char* className, char* methodName);
int FindClassSymbol(char* name, char* className);
int FindMethodSymbol(char* name, char* methodName, char* className);
void InitSymbolTable();
void PrintAllSymbols();
int GetClassSymbolAddress(int);
int GetMethodSymbolAddress(int, int);

#endif
