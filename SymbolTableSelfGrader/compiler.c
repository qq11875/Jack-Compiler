/************************************************************************
University of Leeds
School of Computing
COMP2932- Compiler Design and Construction
The Compiler Module

I confirm that the following code has been developed and written by me and it is entirely the result of my own work.
I also confirm that I have not copied any parts of this program from another person or any other source or facilitated someone to copy this program from me.
I confirm that I will not publish the program online or share it with anyone without permission of the module leader.

Student Name: Chin Kiu YEUNG
Student ID: 201659074
Email: sc22cky@leeds.ac.uk
Date Work Commenced:
*************************************************************************/

#include "compiler.h"

#include <dirent.h>
#include <stdio.h>
#include <string.h>

int InitCompiler() {
    InitSymbolTable();

    return 1;
}

ParserInfo compile(char *dir_name) {
    ParserInfo p;

    // write your code below

    // char file_path[100];
    // strcpy(file_path, dir_name);
    // strcat(file_path, "/");
    // strcat(file_path, "A.jack");

    // InitLexer(file_path);

    // p = Parse();
    // if (p.er != none) {
    //     return p;
    // }

    // p.er = none;
    // return p;

    DIR *d;
    struct dirent *dir;
    d = opendir(dir_name);

    if (d) {
        while ((dir = readdir(d)) != NULL) {
            // Check if the file has a .jack extension
            char *dot = strrchr(dir->d_name, '.');
            if (dot && strcmp(dot, ".jack") == 0) {
                // Construct the file path
                char file_path[1024];
                snprintf(file_path, sizeof(file_path), "%s/%s", dir_name, dir->d_name);

                printf("Compiling file: %s\n", file_path);
                InitLexer(file_path);

                p = Parse();
                if (p.er != none) {
                    // printf("p.er: %i\n", p.er);
                    closedir(d);
                    return p;
                }
            }
            PrintAllSymbols();
        }
        closedir(d);
    }

    p = checkMethodToBeChecked();
    if (p.er != none) {
        return p;
    }

    p.er = none;
    return p;
}

int StopCompiler() {
    // PrintAllSymbols();
    printf("\n\n\n\n\n");
    return 1;
}

#ifndef TEST_COMPILER
void PrintError(ParserInfo p) {
    if (p.er == undecIdentifier) {
        printf("error type: undeclared identifier, line: %i,token: %s\n", p.tk.ln, p.tk.lx);
    } else if (p.er == redecIdentifier) {
        printf("error type: redeclaration of identifier, line: %i,token: %s\n", p.tk.ln, p.tk.lx);
    } else if (p.er == none) {
        printf("No errors\n");
    }
}

int main() {
    printf("Hello, World!\n");
    printf("Initiating compiler...\n");
    InitCompiler();
    printf("Compiling...\n");
    ParserInfo p = compile("UNDECLAR_SUB");
    printf("Printing error...\n");
    PrintError(p);
    printf("Stopping compiler...\n");
    StopCompiler();
    return 1;
}
#endif
