
/************************************************************************
University of Leeds
School of Computing
COMP2932- Compiler Design and Construction
The Symbol Tables Module

I confirm that the following code has been developed and written by me and it is entirely the result of my own work.
I also confirm that I have not copied any parts of this program from another person or any other source or facilitated someone to copy this program from me.
I confirm that I will not publish the program online or share it with anyone without permission of the module leader.

Student Name: Chin Kiu YEUNG
Student ID: 201659074
Email: sc22cky@leeds.ac.uk
Date Work Commenced:
*************************************************************************/

#include "symbols.h"

#include <stdio.h>
#include <string.h>

// Jack Library
const char* JackLibrary[] = {"Math", "String", "Array", "Output", "Screen", "Keyboard", "Memory", "Sys"};

// Jack Library Functions
const char* MathFunctions[] = {"abs", "multiply", "divide", "min", "max", "sqrt"};
const char* StringFunctions[] = {"new", "dispose", "length", "charAt", "setCharAt", "appendChar", "eraseLastChar", "intValue", "setInt", "backSpace", "doubleQuote", "newLine"};
const char* ArrayFunctions[] = {"new", "dispose"};
const char* OutputFunctions[] = {"moveCursor", "printChar", "printString", "printInt", "println", "backSpace"};
const char* ScreenFunctions[] = {"clearScreen", "setColor", "drawPixel", "drawLine", "drawRectangle", "drawCircle"};
const char* KeyboardFunctions[] = {"keyPressed", "readChar", "readLine", "readInt"};
const char* MemoryFunctions[] = {"peek", "poke", "alloc", "deAlloc"};
const char* SysFunctions[] = {"halt", "error", "wait"};

classSymbol St[100];  // class symbol table
int ns;               // number of symbols in the class table
int addressCounter;   // address counter

MethodToBeChecked methodToBeChecked[128];
int methodToBeCheckedCounter = 0;

char* getSymbolType(char* name, char* methodName, char* className) {
    for (int i = 0; i < sizeof(JackLibrary) / sizeof(char*); i++) {
        if (!strcmp(JackLibrary[i], name)) {
            return name;
        }
    }

    int classIndex = FindClass(className);
    int methodIndex = FindMethod(className, methodName);

    int symbolIndex = FindMethodSymbol(name, methodName, className);
    if (symbolIndex != -1) {
        return St[classIndex].methods[methodIndex].symbols[symbolIndex].type;
    }

    symbolIndex = FindClassSymbol(name, className);
    if (symbolIndex != -1) {
        return St[classIndex].symbols[symbolIndex].type;
    }

    return "";
}

void InsertMethodToBeChecked(Token t, char* className) {
    Token tk;
    tk.ec = t.ec;
    strcpy(tk.fl, t.fl);
    tk.ln = t.ln;
    strcpy(tk.lx, t.lx);
    tk.tp = t.tp;

    methodToBeChecked[methodToBeCheckedCounter].tk = tk;
    strcpy(methodToBeChecked[methodToBeCheckedCounter].className, className);
    methodToBeCheckedCounter++;
}

ParserInfo checkMethodToBeChecked() {
    // printf("checking method to be checked\n");
    // printf("methodToBeCheckedCounter: %d\n", methodToBeCheckedCounter);
    // for (int i = 0; i < methodToBeCheckedCounter; i++) {
    //     printf("methodToBeChecked[%d]: %s, line: %d\n", i, methodToBeChecked[i].tk.lx, methodToBeChecked[i].tk.ln);
    // }
    ParserInfo pi;
    if (methodToBeCheckedCounter == 0) {
        pi.er = none;
        return pi;
    }

    for (int i = 0; i < methodToBeCheckedCounter; i++) {
        pi.tk = methodToBeChecked[i].tk;
        pi.er = undecIdentifier;

        for (int j = 0; j < sizeof(JackLibrary) / sizeof(char*); j++) {
            if (!strcmp(JackLibrary[j], methodToBeChecked[i].tk.lx)) {
                pi.er = none;
                break;
            }
        }
        if (pi.er != undecIdentifier) {
            continue;
        }
        if (!strcmp(methodToBeChecked[i].className, "")) {
            // printf("methodToBeChecked[%d].className: %s\n", i, methodToBeChecked[i].className);
            for (int j = 0; j < ns; j++) {
                if (!strcmp(St[j].name, methodToBeChecked[i].tk.lx)) {
                    pi.er = none;
                    break;
                }
                for (int k = 0; k < sizeof(JackLibrary) / sizeof(char*); k++) {
                    if (!strcmp(JackLibrary[k], methodToBeChecked[i].tk.lx)) {
                        pi.er = none;
                        break;
                    }
                }
                for (int k = 0; k < St[j].nm; k++) {
                    // printf("St[%d].methods[%d].name: %s\n", j, k, St[j].methods[k].name);
                    if (!strcmp(St[j].methods[k].name, methodToBeChecked[i].tk.lx)) {
                        pi.er = none;
                        break;
                    }
                }
            }
        } else {
            if (!strcmp("Math", methodToBeChecked[i].className)) {
                for (int j = 0; j < sizeof(MathFunctions) / sizeof(char*); j++) {
                    if (!strcmp(MathFunctions[j], methodToBeChecked[i].tk.lx)) {
                        pi.er = none;
                        break;
                    }
                }
                if (pi.er != none) {
                    return pi;
                } else {
                    continue;
                }
            }
            if (!strcmp("String", methodToBeChecked[i].className)) {
                for (int j = 0; j < sizeof(StringFunctions) / sizeof(char*); j++) {
                    if (!strcmp(StringFunctions[j], methodToBeChecked[i].tk.lx)) {
                        pi.er = none;
                        break;
                    }
                }
                if (pi.er != none) {
                    return pi;
                } else {
                    continue;
                }
            }
            if (!strcmp("Array", methodToBeChecked[i].className)) {
                for (int j = 0; j < sizeof(ArrayFunctions) / sizeof(char*); j++) {
                    if (!strcmp(ArrayFunctions[j], methodToBeChecked[i].tk.lx)) {
                        pi.er = none;
                        break;
                    }
                }
                if (pi.er != none) {
                    return pi;
                } else {
                    continue;
                }
            }
            if (!strcmp("Output", methodToBeChecked[i].className)) {
                for (int j = 0; j < sizeof(OutputFunctions) / sizeof(char*); j++) {
                    if (!strcmp(OutputFunctions[j], methodToBeChecked[i].tk.lx)) {
                        pi.er = none;
                        break;
                    }
                }
                if (pi.er != none) {
                    return pi;
                } else {
                    continue;
                }
            }
            if (!strcmp("Screen", methodToBeChecked[i].className)) {
                for (int j = 0; j < sizeof(ScreenFunctions) / sizeof(char*); j++) {
                    if (!strcmp(ScreenFunctions[j], methodToBeChecked[i].tk.lx)) {
                        pi.er = none;
                        break;
                    }
                }
                if (pi.er != none) {
                    return pi;
                } else {
                    continue;
                }
            }
            if (!strcmp("Keyboard", methodToBeChecked[i].className)) {
                for (int j = 0; j < sizeof(KeyboardFunctions) / sizeof(char*); j++) {
                    if (!strcmp(KeyboardFunctions[j], methodToBeChecked[i].tk.lx)) {
                        pi.er = none;
                        break;
                    }
                }
                if (pi.er != none) {
                    return pi;
                } else {
                    continue;
                }
            }
            if (!strcmp("Memory", methodToBeChecked[i].className)) {
                for (int j = 0; j < sizeof(MemoryFunctions) / sizeof(char*); j++) {
                    if (!strcmp(MemoryFunctions[j], methodToBeChecked[i].tk.lx)) {
                        pi.er = none;
                        break;
                    }
                }
                if (pi.er != none) {
                    return pi;
                } else {
                    continue;
                }
            }
            if (!strcmp("Sys", methodToBeChecked[i].className)) {
                for (int j = 0; j < sizeof(SysFunctions) / sizeof(char*); j++) {
                    if (!strcmp(SysFunctions[j], methodToBeChecked[i].tk.lx)) {
                        pi.er = none;
                        break;
                    }
                }
                if (pi.er != none) {
                    return pi;
                } else {
                    continue;
                }
            }

            if (FindClass(methodToBeChecked[i].tk.lx) != -1) {
                pi.er = none;
                continue;
            }
            int classIndex = FindClass(methodToBeChecked[i].className);

            for (int j = 0; j < St[classIndex].nm; j++) {
                if (!strcmp(St[classIndex].methods[j].name, methodToBeChecked[i].tk.lx)) {
                    pi.er = none;
                    break;
                }
            }
        }

        if (pi.er != none) {
            return pi;
        }
    }
    pi.er = none;
    return pi;
}

void InsertClass(char* name) {
    strcpy(St[ns].name, name);
    St[ns].ns = 0;
    St[ns].nm = 0;
    ns++;
}

void InsertMethod(char* methodName, char* className) {
    int classIndex = FindClass(className);
    strcpy(St[classIndex].methods[St[classIndex].nm].name, methodName);

    symbol* s = &St[classIndex].methods[St[classIndex].nm].symbols[0];
    strcpy(s->name, "this");
    strcpy(s->type, className);
    s->kind = argKind;
    s->address = addressCounter;
    addressCounter++;
    St[classIndex].methods[St[classIndex].nm].ns = 1;

    St[classIndex].nm++;
}

void InsertClassSymbol(char* name, char* type, Kinds kind, char* className) {
    int classIndex = FindClass(className);
    symbol* s = &St[classIndex].symbols[St[classIndex].ns];
    strcpy(s->name, name);
    strcpy(s->type, type);
    s->kind = kind;
    s->address = addressCounter;
    addressCounter++;
    St[classIndex].ns++;
}

void InsertMethodSymbol(char* className, char* name, char* type, Kinds kind) {
    int classIndex = FindClass(className);
    classSymbol* class = &St[classIndex];
    // printf("inserting symbol %s in method %s of class %s\n", name, St[classIndex].methods[class->nm - 1].name, className);

    symbol* s = &class->methods[class->nm - 1].symbols[class->methods[class->nm - 1].ns];

    strcpy(s->name, name);
    strcpy(s->type, type);
    s->kind = kind;
    s->address = addressCounter;
    addressCounter++;
    class->methods[class->nm - 1].ns++;
}

int FindClass(char* name) {
    for (int i = 0; i < ns; i++) {
        if (!strcmp(St[i].name, name)) {
            return i;
        }
    }
    return -1;
}

int FindMethod(char* className, char* methodName) {
    // printf("finding method %s in class %s\n", methodName, className);

    int classIndex = FindClass(className);
    for (int i = 0; i < St[classIndex].nm; i++) {
        if (!strcmp(St[classIndex].methods[i].name, methodName)) {
            return i;
        }
    }

    return -1;
}

int FindClassSymbol(char* name, char* className) {
    // printf("finding class symbol %s in class %s\n", name, className);
    int classIndex = FindClass(className);
    for (int i = 0; i < St[classIndex].ns; i++) {
        if (!strcmp(St[classIndex].symbols[i].name, name)) {
            return i;
        }
    }
    return -1;
}

int FindMethodSymbol(char* name, char* methodName, char* className) {
    // printf("finding method symbol %s in method %s in class %s\n", name, methodName, className);
    int classIndex = FindClass(className);
    int methodIndex = FindMethod(className, methodName);

    // printf("classIndex: %d, methodIndex: %d\n", classIndex, methodIndex);
    for (int i = 0; i < St[classIndex].methods[methodIndex].ns; i++) {
        if (!strcmp(St[classIndex].methods[methodIndex].symbols[i].name, name)) {
            return i;
        }
    }
    return -1;
}

void InitSymbolTable() {
    ns = 0;
    addressCounter = 0;
    methodToBeCheckedCounter = 0;
}

void PrintAllSymbols() {
    for (int i = 0; i < ns; i++) {
        printf("Class: %s, numOfSymbols: %d, numOfMethods: %d\n", St[i].name, St[i].ns, St[i].nm);
        for (int j = 0; j < St[i].ns; j++) {
            printf("\tSymbol: %s, Type: %s, Kind: %d, Address: %d\n", St[i].symbols[j].name, St[i].symbols[j].type, St[i].symbols[j].kind, St[i].symbols[j].address);
        }
        for (int j = 0; j < St[i].nm; j++) {
            printf("\tMethod: %s\n", St[i].methods[j].name);
            for (int k = 0; k < St[i].methods[j].ns; k++) {
                printf("\t\tSymbol: %s, Type: %s, Kind: %d, Address: %d\n", St[i].methods[j].symbols[k].name, St[i].methods[j].symbols[k].type, St[i].methods[j].symbols[k].kind, St[i].methods[j].symbols[k].address);
            }
        }
    }
}

int GetClassSymbolAddress(int) {
}

int GetMethodSymbolAddress(int, int) {
}
