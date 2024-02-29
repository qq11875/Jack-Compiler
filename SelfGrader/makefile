all: lexer LexerGrader

lexer:
	cc -std=c99 lexer.c -o lexer

LexerGrader:
	cc -std=c99 lexer.c LexerGrader.c -o mylexertests

clean:
	rm -f lexer mylexertests