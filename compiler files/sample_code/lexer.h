#pragma once
#define NumberKeywords 12

typedef enum { key, id, num, sym, eof } TokenType;
typedef struct {
	char x[128]; // the lexeme of the token
	TokenType t;
	int ln;
} Token;

Token GetToken();
Token PeekToken();
int Init();
