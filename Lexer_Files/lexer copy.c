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


#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "lexer.h"


// YOU CAN ADD YOUR OWN FUNCTIONS, DECLARATIONS AND VARIABLES HERE
char* resword[] = {"class", "field", "int", "char", "boolean", "constructor", "let", "do", "if", "else", "while", "return",
                   "true", "false", "null", "void", "method", "function", "this", "var"};

char symbol[] = {'{', '}', ',', ';', '(', ')', '[', ']', '.', '+', '-', '*', '/', '&', '|', '<', '>', '=', '~'};


char* lexeme[8192];
int lexeme_count = 0;
int read_count = 0;

Token tokens[8192];
int token_count = 0;





// IMPLEMENT THE FOLLOWING functions
//***********************************

// Initialise the lexer to read from source file
// file_name is the name of the source file
// This requires opening the file and making any necessary initialisations of the lexer
// If an error occurs, the function should return 0
// if everything goes well the function should return 1
int InitLexer (char* file_name)
{
  FILE *fp = fopen(file_name, "r");
  if (fp == NULL) {
    return 0;
  }

  char c;
  char buffer[1024];
  int buffer_count = 0;
  
  while ((c = fgetc(fp)) != EOF) {

    buffer[buffer_count] = c;
    // printf("%d ", buffer_count);
    // printf("%c\n", c);
    // printf("%c", c);
    buffer_count++;

    if (buffer_count > 1) {
      if (buffer[buffer_count - 1] == '/' && buffer[buffer_count - 2] == '/') {
        if (buffer_count > 2) {
          buffer[buffer_count - 2] = '\0';
          char* temp = (char*)malloc(buffer_count * sizeof(char) - 2);
          strncpy(temp, buffer, buffer_count - 2);
          lexeme[lexeme_count] = temp;
          // printf("abc %d ", buffer_count);
          // printf("%s\n", lexeme[lexeme_count]);
          lexeme_count++;
          buffer_count = 0;
        }
        // while (fgetc(fp) != '\n' && c != EOF) {
        //   continue;
        // }
        while ((c = fgetc(fp)) != '\n' && c != EOF) {
          continue;
        }
        buffer_count = 0;
        // printf("comment\n");
        continue;
      }


    if (c == ' ' || c == '\n' || c == '\t') {
      if (buffer_count == 2) {
        buffer_count = 0;
        continue;
      }

      buffer[buffer_count - 1] = '\0';
      char* temp = (char*)malloc(buffer_count * sizeof(char) - 1);
      strncpy(temp, buffer, buffer_count);
      lexeme[lexeme_count] = temp;
      // printf("the count is %d\n", buffer_count);
      // printf("the lexeme is \"%s\"\n", lexeme[lexeme_count]);
      // printf("cba %d ", buffer_count);
      // printf("%s\n", lexeme[lexeme_count]);
      lexeme_count++;
      buffer_count = 0;
    }

    // printf("%c", c);
    }
    if (lexeme_count > 10) {
      break;
    }
  }

  if (buffer_count > 0) {
    char* temp = (char*)malloc(buffer_count * sizeof(char));
    strncpy(temp, buffer, buffer_count);
    lexeme[lexeme_count] = temp;
    lexeme_count++;
  }

  fclose(fp);

  return 1;
}


// Get the next token from the source file
Token GetNextToken ()
{
	Token t;
  t.tp = ERR;
  return t;
}

// peek (look) at the next token in the source file without removing it from the stream
Token PeekNextToken ()
{
  Token t;
  t.tp = ERR;
  return t;
}

// clean out at end, e.g. close files, free memory, ... etc
int StopLexer ()
{
	return 0;
}

// do not remove the next line
#ifndef TEST
int main (int agrc, char* argv[])
{
	// implement your main function here
  // NOTE: the autograder will not use your main function

  InitLexer(argv[1]);

  printf("%s\n", lexeme[0]);
  printf("%s\n", lexeme[1]);
  printf("%s\n", lexeme[2]);

  for (int i = 0; i < 1; i++) {
    printf("%s\n", resword[i]);
  }

  Token nextToken = GetNextToken();
  while (nextToken.tp != ERR) {
    printf("< %s, %d, %s, %s >\n", nextToken.fl, nextToken.ln, nextToken.lx, nextToken.tp);
    nextToken = GetNextToken();
  }

  
	return 0;
}
// do not remove the next line
#endif
