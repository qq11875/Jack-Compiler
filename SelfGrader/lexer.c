/************************************************************************
University of Leeds
School of Computing
COMP2932- Compiler Design and Construction
Lexer Module

I confirm that the following code has been developed and written by me and it is entirely the result of my own work.
I also confirm that I have not copied any parts of this program from another person or any other source or facilitated someone to copy this program from me.
I confirm that I will not publish the program online or share it with anyone without permission of the module leader.

Student Name: Chin Kiu YEUNG
Student ID: 201659074
Email: sc22cky@leeds.ac.uk
Date Work Commenced:
*************************************************************************/

#include "lexer.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define numberOfKeywords 21
#define numberOfSymbols 19

char* tokenTypeToString(int type) {
    switch (type) {
        case 0:
            return "RESWORD";
        case 1:
            return "ID";
        case 2:
            return "INT";
        case 3:
            return "SYMBOL";
        case 4:
            return "STRING";
        case 5:
            return "EOFile";
        case 6:
            return "ERR";
    }

    return "ERR";
}

// YOU CAN ADD YOUR OWN FUNCTIONS, DECLARATIONS AND VARIABLES HERE
const char* keywords[numberOfKeywords] = {"class", "field", "int", "char", "boolean", "constructor", "let", "do", "if", "else", "while", "return",
                                          "true", "false", "null", "void", "method", "function", "this", "var", "static"};

char* symbols[numberOfSymbols] = {"{", "}", ",", ";", "(", ")", "[", "]", ".", "+", "-", "*", "/", "&", "|", "<", ">", "=", "~"};

FILE* f;
char* fileName;
int TokenReady;
Token t;
int LineCount;
int openComment;
int openQuote;

int isKeyword(char* str) {
    for (int i = 0; i < numberOfKeywords; i++) {
        if (!strcmp(str, keywords[i])) {
            return 1;
        }
    }
    return 0;
}

int eatWS() {
    int c;

    c = getc(f);

    while (c != EOF && isspace(c)) {
        if ((char)c == '\n') {
            LineCount++;
        }
        c = getc(f);
    }

    if (c == '/') {
        c = getc(f);
        if (c == '/') {
            c = getc(f);
            if (c == '\n') {
                LineCount++;
            }
            while (c != EOF && c != '\n') {
                c = getc(f);
                if ((char)c == '\n') {
                    LineCount++;
                }
            }
            if (c == EOF) {
                return c;
            }
            c = getc(f);
            if (isspace(c) || c == '/') {
                ungetc(c, f);
                return eatWS();
            }
        } else if (c == '*') {
            openComment = 1;
            c = getc(f);
            while (c != EOF) {
                if ((char)c == '\n') {
                    LineCount++;
                }
                if (c == '*') {
                    c = getc(f);
                    if (c == '/') {
                        openComment = 0;
                        return eatWS();
                    } else {
                        ungetc(c, f);
                    }
                }
                c = getc(f);
            }
        } else {
            ungetc(c, f);
            return '/';
        }
    }
    return c;
}

Token BuildToken() {
    t.tp = SYMBOL;
    strcpy(t.fl, fileName);
    int c = eatWS();

    if (c == EOF) {
        if (openComment) {
            t.tp = ERR;
            strcpy(t.lx, "Error: unexpected eof in comment");
            t.ln = LineCount;
            return t;
        }

        t.tp = EOFile;
        strcpy(t.lx, "End of File");
        t.ln = LineCount;
        return t;
    }

    char tmp[128];
    int i = 0;

    if (isalpha(c) || c == '_') {
        while (c != EOF && (isalnum(c) || c == '_')) {
            tmp[i++] = c;
            c = getc(f);
        }
        tmp[i] = '\0';
        ungetc(c, f);

        strcpy(t.lx, tmp);
        if (isKeyword(tmp)) {
            t.tp = RESWORD;
        } else {
            t.tp = ID;
        }
        t.ln = LineCount;
        return t;
    } else if (c == '"') {
        openQuote = 1;
        c = getc(f);
        while (c != EOF && c != '"') {
            tmp[i++] = c;
            c = getc(f);
            if ((char)c == '\n') {
                t.tp = ERR;
                strcpy(t.lx, "Error: new line in string constant");
                t.ln = LineCount;
                return t;
            }
        }
        openQuote = 0;

        if (c == EOF) {
            t.tp = ERR;
            strcpy(t.lx, "Error: unexpected eof in string constant");
            t.ln = LineCount;
            return t;
        }

        tmp[i] = '\0';
        strcpy(t.lx, tmp);
        t.tp = STRING;
        t.ln = LineCount;
        return t;
    } else if (isdigit(c)) {
        while (c != EOF && isdigit(c)) {
            tmp[i++] = c;
            c = getc(f);
        }
        if (c == '.') {
            tmp[i++] = c;
            c = getc(f);
            while (c != EOF && isdigit(c)) {
                tmp[i++] = c;
            }
            tmp[i] = '\0';
        } else {
            tmp[i] = '\0';
            ungetc(c, f);
        }
        strcpy(t.lx, tmp);
        t.tp = INT;
        t.ln = LineCount;
        return t;
    } else if (isalnum(c) != 0) {
        tmp[0] = c;
        tmp[1] = '\0';
        strcpy(t.lx, tmp);
        t.tp = STRING;
        t.ln = LineCount;
        return t;
    } else {
        for (int i = 0; i < numberOfSymbols; i++) {
            if (c == symbols[i][0]) {
                t.tp = SYMBOL;
                tmp[0] = c;
                tmp[1] = '\0';
                strcpy(t.lx, tmp);
                t.ln = LineCount;
                return t;
            }
        }
        t.tp = ERR;
        strcpy(t.lx, "Error: illegal symbol in source file");
        t.ln = LineCount;
        return t;
    }
}

// IMPLEMENT THE FOLLOWING functions
//***********************************

// Initialise the lexer to read from source file
// file_name is the name of the source file
// This requires opening the file and making any necessary initialisations of the lexer
// If an error occurs, the function should return 0
// if everything goes well the function should return 1
int InitLexer(char* file_name) {
    f = fopen(file_name, "r");
    if (f == 0) {
        return 0;
    }
    fileName = file_name;

    TokenReady = 0;
    LineCount = 1;
    openComment = 0;
    openQuote = 0;

    return 1;
}

// Get the next token from the source file
Token GetNextToken() {
    if (TokenReady) {
        TokenReady = 0;
        return t;
    }
    t = BuildToken();
    TokenReady = 0;
    return t;
}

// peek (look) at the next token in the source file without removing it from the stream
Token PeekNextToken() {
    if (TokenReady) {
        return t;
    }
    t = BuildToken();
    TokenReady = 1;

    return t;
}

// clean out at end, e.g. close files, free memory, ... etc
int StopLexer() {
    if (f != 0) {
        fclose(f);
    }

    return 0;
}

// do not remove the next line
#ifndef TEST
int main(int argc, char* argv[]) {
    // implement your main function here
    // NOTE: the autograder will not use your main function

    InitLexer(argv[1]);
    Token t = GetNextToken();
    while (t.tp != ERR && t.tp != EOFile) {
        printf("<%s, %u, %s, %s>\n", argv[1], t.ln, t.lx, tokenTypeToString(t.tp));
        t = GetNextToken();
    }
    printf("<%s, %u, %s, %s>\n", argv[1], t.ln, t.lx, tokenTypeToString(t.tp));
    StopLexer();

    return 0;
}
// do not remove the next line
#endif
