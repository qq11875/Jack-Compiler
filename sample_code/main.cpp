#include "lexer.h"
#include "parser.h"
#include "symbol.h"

#include <stdio.h>

int main()
{
	int s = Init();
	if (s == 0)
	{
		printf("Error can't open file");
		return 0;
	}
	InitSymbolTable();
	prog();

	PrintAllSymbols();
	/*
	Token t;
	t = GetToken();
	while (t.t != eof)
	{
		printf("%s, %i\n", t.x, t.t);
		t = GetToken();
	}
	*/
}
