# cc -std=c99 lexer.h parser.h lexer.c parser.c -o parser

# ./parser test.txt

rm -f parser.c
cp ../Parser\ Files/parser.c .

clear

cc -std=c99 lexer.h lexer.c parser.h parser.c ParserGrader.c
./a.out