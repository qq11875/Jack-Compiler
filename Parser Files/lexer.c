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

// YOU CAN ADD YOUR OWN FUNCTIONS, DECLARATIONS AND VARIABLES HERE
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

void tokenisation(char* file_name) {
  // printf("%s\n", line[1]);
    // printf("read_line_count: %d, line_count: %d\n", read_line_count, line_count);

    Token t;

    int short_comment_mode = 0;
    int long_comment_mode = 0;
    int long_comment_mode_start_line = 0;
    int string_input_mode = 0;
    int string_input_mode_start_line = 0;

    for (int i = read_line_count; i < line_count; i++) {
        // printf("%s\n", line[i]);
        if (strcmp(line[i], "\n") == 0 || strcmp(line[i], "\r") == 0 || strcmp(line[i], "") == 0) {
            continue;
        }
        char buffer[1024];
        int buffer_count = 0;

        for (int j = 0; j < strlen(line[i]); j++) {
            buffer[buffer_count] = line[i][j];
            buffer_count++;

            if (line[i][j] == '"' && string_input_mode == 0 && long_comment_mode == 0 && short_comment_mode == 0) {
                string_input_mode = 1;
                string_input_mode_start_line = i;
                continue;
            }

            if (lexeme_count > 1) {
              if (long_comment_mode == 0 && short_comment_mode == 0) {
                if (strcmp(lexeme[lexeme_count - 2], "/") == 0 && strcmp(lexeme[lexeme_count - 1], "*") == 0) {
                  long_comment_mode = 1;
                  long_comment_mode_start_line = i;
                  lexeme_count -= 2;
                  continue;
                }
              }
              if (short_comment_mode == 0 && long_comment_mode == 0) {
                if (strcmp(lexeme[lexeme_count - 2], "/") == 0 && strcmp(lexeme[lexeme_count - 1], "/") == 0) {
                  short_comment_mode = 1;
                  lexeme_count -= 2;
                  continue;
                }
              }
            }

            if (long_comment_mode == 1) {
              if (buffer[buffer_count - 2] == '*' && buffer[buffer_count - 1] == '/') {
                long_comment_mode = 0;
                buffer_count = 0;
                continue;
              }
              continue;
            }

            if (short_comment_mode == 1) {
              if (line[i][j] == '\n' || line[i][j] == '\r' || line[i][j] == '\0' || j == strlen(line[i]) - 1) {
                short_comment_mode = 0;
                buffer_count = 0;
                continue;
              }
              continue;
            }

            if (string_input_mode == 1) {
              if (line[i][j] == '\n') {
                  t.tp = ERR;
                  t.ln = i + 1;
                  strcpy(t.lx, "Error: new line in string constant");
                  strcpy(t.fl, file_name);
                  tokens[token_count] = t;
                  token_count++;
              }
              if (line[i][j] == '"') {
                  buffer[buffer_count] = '\0';
                  char* temp = (char*)malloc(buffer_count * sizeof(char));
                  strncpy(temp, buffer, buffer_count);
                  lexeme[lexeme_count] = temp;
                  lexeme_count++;
                  buffer_count = 0;
                  string_input_mode = 0;
              }
              continue;
            }

            if (line[i][j] == ';' || line[i][j] == '{' || line[i][j] == '}' || line[i][j] == '(' || line[i][j] == ')' || line[i][j] == '[' || line[i][j] == ']' || line[i][j] == '.' || line[i][j] == ',' || line[i][j] == '+' || line[i][j] == '-' || line[i][j] == '*' || line[i][j] == '/' || line[i][j] == '&' || line[i][j] == '|' || line[i][j] == '<' || line[i][j] == '>' || line[i][j] == '=' || line[i][j] == EOF || line[i][j] == '~') {
                if (buffer_count > 1) {
                    buffer[buffer_count - 1] = '\0';
                    char* temp = (char*)malloc(buffer_count * sizeof(char) - 1);
                    strncpy(temp, buffer, buffer_count);
                    lexeme[lexeme_count] = temp;
                    lexeme_count++;
                }

                char* temp = (char*)malloc(2 * sizeof(char));
                strncpy(temp, &line[i][j], 1);
                lexeme[lexeme_count] = temp;
                lexeme_count++;
                buffer_count = 0;

                continue;
            }

            if (buffer[buffer_count - 1] == ' ' || buffer[buffer_count - 1] == '\n' || buffer[buffer_count - 1] == '\t' || buffer[buffer_count - 1] == '\r') {
                if (buffer_count == 1) {
                    buffer_count = 0;
                    continue;
                }

                buffer[buffer_count - 1] = '\0';
                char* temp = (char*)malloc(buffer_count * sizeof(char) - 1);
                strncpy(temp, buffer, buffer_count);
                lexeme[lexeme_count] = temp;
                // printf("buffer_count: %d, lexeme: %s\n", buffer_count, lexeme[lexeme_count]);
                lexeme_count++;
                buffer_count = 0;
            }
        }

        if (buffer_count > 0 && string_input_mode == 0 && long_comment_mode == 0) {
            char* temp = (char*)malloc(buffer_count * sizeof(char));
            strncpy(temp, buffer, buffer_count);
            lexeme[lexeme_count] = temp;
            lexeme_count++;
        }

        for (int j = read_lexeme_count; j < lexeme_count; j++) {
            // printf("j: %d, lexeme: %s\n", j, lexeme[j]);
            int tokenlise_flag = 0;
            for (int k = 0; k < resword_count; k++) {
                if ((strcmp(lexeme[j], resword[k]) == 0) && (tokenlise_flag == 0)) {
                    t.tp = RESWORD;
                    t.ln = i + 1;
                    strcpy(t.lx, lexeme[j]);
                    strcpy(t.fl, file_name);
                    tokens[token_count] = t;
                    token_count++;
                    tokenlise_flag = 1;
                }
            }

            if (tokenlise_flag == 0) {
                if (isdigit(lexeme[j][0])) {
                    t.tp = INT;
                    t.ln = i + 1;
                    strcpy(t.lx, lexeme[j]);
                    strcpy(t.fl, file_name);
                    tokens[token_count] = t;
                    token_count++;
                    tokenlise_flag = 1;
                }
            }

            if (tokenlise_flag == 0) {
              if (lexeme[j][0] == EOF) {
                t.tp = EOFile;
                t.ln = i + 1;
                strcpy(t.lx, "End of File");
                strcpy(t.fl, file_name);
                tokens[token_count] = t;
                token_count++;
                tokenlise_flag = 1;
              }
            }

            if (tokenlise_flag == 0) {
                for (int k = 0; k < symbol_count; k++) {
                    if ((strcmp(lexeme[j], symbol[k]) == 0) && (tokenlise_flag == 0)) {
                        t.tp = SYMBOL;
                        t.ln = i + 1;
                        strcpy(t.lx, lexeme[j]);
                        strcpy(t.fl, file_name);
                        tokens[token_count] = t;
                        token_count++;
                        tokenlise_flag = 1;
                    }
                }
            }

            if (tokenlise_flag == 0) {
                if (lexeme[j][0] == '"') {
                    t.tp = STRING;
                    t.ln = i + 1;
                    strcpy(t.lx, getPartialString(lexeme[j], 1, strlen(lexeme[j]) - 1));
                    strcpy(t.fl, file_name);
                    tokens[token_count] = t;
                    token_count++;
                    tokenlise_flag = 1;
                }
            }

            if (tokenlise_flag == 0) {
                if (isalpha(lexeme[j][0]) || lexeme[j][0] == '_') {
                    t.tp = ID;
                    t.ln = i + 1;
                    strcpy(t.lx, lexeme[j]);
                    strcpy(t.fl, file_name);
                    tokens[token_count] = t;
                    token_count++;
                    tokenlise_flag = 1;
                } else {
                    t.tp = ERR;
                    t.ln = i + 1;
                    strcpy(t.lx, "Error: illegal symbol in source file");
                    strcpy(t.fl, file_name);
                    tokens[token_count] = t;
                    token_count++;
                    tokenlise_flag = 1;
                }
            }

            read_lexeme_count++;

        }
    }

    if (string_input_mode == 1) {
        t.tp = ERR;
        t.ln = string_input_mode_start_line + 1;
        strcpy(t.lx, "Error: unexpected eof in string constant");
        tokens[token_count] = t;
        token_count++;
    }

    if (long_comment_mode == 1) {
        t.tp = ERR;
        t.ln = line_count;
        strcpy(t.lx, "Error: unexpected eof in comment");
        tokens[token_count] = t;
        token_count++;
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
    line_count = 0;
    read_line_count = 0;
    lexeme_count = 0;
    read_lexeme_count = 0;
    token_count = 0;
    read_token_count = 0;
    FILE* fp = fopen(file_name, "r");
    if (fp == NULL) {
        return 0;
    }

    char c;
    char buffer[1024];
    int buffer_count = 0;

    while (1) {
        c = fgetc(fp);
        buffer[buffer_count] = c;
        // printf("%d ", buffer_count);
        // printf("%c\n", c);
        // printf("%c", c);
        buffer_count++;

        if (c == '\n' && buffer_count == 1) {
            char* temp = (char*)malloc(2 * sizeof(char));
            strncpy(temp, &c, 1);
            line[line_count] = temp;
            line_count++;
            buffer_count = 0;
            continue;
        }

        if (buffer_count > 1) {
            if (c == '\n') {
                if (buffer_count == 2) {
                    buffer_count = 0;
                    char* temp = (char*)malloc(3 * sizeof(char));
                    strncpy(temp, buffer, 2);
                    line[line_count] = temp;
                    line_count++;
                    continue;
                }

                buffer[buffer_count] = '\0';
                buffer_count++;
                char* temp = (char*)malloc(buffer_count * sizeof(char));
                strncpy(temp, buffer, buffer_count);
                line[line_count] = temp;
                // printf("the count is %d\n", buffer_count);
                // printf("the lexeme is \"%s\"\n", lexeme[lexeme_count]);
                // printf("cba %d ", buffer_count);
                // printf("%s\n", lexeme[lexeme_count]);
                line_count++;
                buffer_count = 0;
            }
            // printf("%c", c);
        }
        if (c == EOF) {
                buffer[buffer_count] = '\0';
                buffer_count++;
                char* temp = (char*)malloc(buffer_count * sizeof(char));
                strncpy(temp, buffer, buffer_count);
                line[line_count] = temp;
                line_count++;
                buffer_count = 0;
                break;
            }
    }

//    if (buffer_count > 0) {
//        char* temp = (char*)malloc(buffer_count * sizeof(char));
//        strncpy(temp, buffer, buffer_count);
//        line[line_count] = temp;
//        line_count++;
//    }



    fclose(fp);

    // for (int i = 0; i < line_count; i++) {
    //   printf("%s\n", line[i]);
    // }

    tokenisation(file_name);


    return 1;
}

// Get the next token from the source file
Token GetNextToken() {
    Token t;
    t.tp = ERR;

    t = tokens[read_token_count];
    read_token_count++;
    

    return t;
}

// peek (look) at the next token in the source file without removing it from the stream
Token PeekNextToken() {
    Token t;
    t.tp = ERR;

    t = tokens[read_token_count];

    return t;
}

// clean out at end, e.g. close files, free memory, ... etc
int StopLexer() {
    line_count = 0;
    read_line_count = 0;
    lexeme_count = 0;
    read_lexeme_count = 0;
    token_count = 0;
    read_token_count = 0;
    return 0;
}

// do not remove the next line
#ifndef TEST
int lexer(int agrc, char* argv[]) {
    // implement your main function here
    // NOTE: the autograder will not use your main function

    InitLexer(argv[1]);

    // printf("%s\n", line[0]);
    // printf("%s\n", line[1]);
    // printf("%s\n", line[2]);
    // printf("%s\n", line[3]);

    
    // Token t = GetNextToken();
    // printf("< %s, %d, %s, %s >\n", t.fl, t.ln, t.lx, tokenTypeToString(t.tp));

    Token t;
    while (read_token_count < token_count) {
        t = GetNextToken();
        printf("< %s, %d, %s, %s >\n", t.fl, t.ln, t.lx, tokenTypeToString(t.tp));
        if (t.tp == ERR || t.tp == EOF) {
            break;
        }
    }
    // for (int i = 0; i < token_count; i++) {
    //     strcpy(tokens[i].fl, argv[1]);
    //     printf("< %s, %d, %s, %s >\n", tokens[i].fl, tokens[i].ln, tokens[i].lx, tokenTypeToString(tokens[i].tp));
    //     if (tokens[i].tp == ERR) {
    //       return 0;
    //     }
    // }


    // char test = '{';
    // printf("%c\n", test);

    // printf("%s\n", lexeme[2]);

    // printf("strcmp(lexeme[2], &test) == %d\n", strcmp(lexeme[2], test));

    // for (int i = 0; i < line_count; i++) {
    //   char* temp = line[i];
    //   if (strcmp(temp, "\n") == 0) {
    //     printf("line %d: %s\n", i+1, "newline");
    //   } else {
    //     printf("line %d: %s\n", i+1, line[i]);
    //   }
    // }

    return 0;
}
// do not remove the next line
#endif
