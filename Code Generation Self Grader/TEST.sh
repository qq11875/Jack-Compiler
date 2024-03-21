# cc -std=c99 lexer.h parser.h lexer.c parser.c -o parser

# ./parser test.txt

rm -f symbols.c symbols.h compiler.c compiler.h
cp ../compiler\ files/symbols.c .
cp ../compiler\ files/symbols.h .
cp ../compiler\ files/compiler.c .
cp ../compiler\ files/compiler.h .
cp ../compiler\ files/parser.c .
cp ../compiler\ files/lexer.c .

clear


cc -std=c99 lexer.h parser.h symbols.h compiler.h lexer.c parser.c symbols.c compiler.c CodeGrader.c
./a.out