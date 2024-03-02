all: parser

parser:
	cc -std=c99 lexer.h lexer.c parser.c

test:
	cc lexer.h parser.h test.c

clean:
	rm -f parser