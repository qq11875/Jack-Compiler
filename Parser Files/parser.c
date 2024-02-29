#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "lexer.h"
#include "parser.h"


// you can declare prototypes of parser functions below

char* resword[] = {"class", "field", "int", "char", "boolean", "constructor", "let", "do", "if", "else", "while", "return",
                   "true", "false", "null", "void", "method", "function", "this", "var", "static"};
int resword_count = 21;

// char symbol[] = {'{', '}', ',', ';', '(', ')', '[', ']', '.', '+', '-', '*', '/', '&', '|', '<', '>', '='};
char* symbol[] = {"{", "}", ",", ";", "(", ")", "[", "]", ".", "+", "-", "*", "/", "&", "|", "<", ">", "=", "~"};
int symbol_count = 19;

char* line[8192];
int line_count = 0;
int read_line_count = 0;

char* lexeme[8192];
int lexeme_count = 0;
int read_lexeme_count = 0;

Token tokens[8192];
int token_count = 0;
int read_token_count = 0;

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

char* getPartialString(char* str, int start, int end) {
    char* temp = (char*)malloc((end - start + 1 + 1) * sizeof(char));
    strncpy(temp, &str[start], end - start);
    temp[end - start] = '\0';
    return temp;
}



int InitParser (char* file_name)
{

	return 1;
}

ParserInfo Parse ()
{
	ParserInfo pi;

	// implement the function


	pi.er = none;
	return pi;
}


int StopParser ()
{
	return 1;
}

#ifndef TEST_PARSER
int main (int argc, char* argv[])
{




	return 1;
}
#endif
