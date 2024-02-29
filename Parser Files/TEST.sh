cc -std=c99 lexer.c -o lexer

cc -std=c99 lexer.h parser.h lexer.c parser.c

# ./lexer test.txt
