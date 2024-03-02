#include "parser.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lexer.h"

// you can declare prototypes of parser functions below
FILE* f;

void ParseError(Token t, SyntaxErrors error) {
    if (error) {
        printf("Syntax Error at line %d\n", t.ln);
        printf("Token: %s\n", t.lx);
        printf("Error: %d\n", error);
        exit(error);
    } else {
        printf("no error for now\n");
    }
}

void memberDeclar();
void classVarDeclar();
void type();
void subroutineDec();
void parameterList();
void subroutineBody();
void stmt();
void varDeclarStmt();
void letStmt();
void ifStmt();
void whileStmt();
void doStmt();
void subroutineCall();
void exprList();
void returnStmt();
void expr();
void relationalExpr();
void arithExpr();
void term();
void factor();
void operand();

void memberDeclar() {
    Token t = PeekNextToken();
    if (!strcmp(t.lx, "static") || !strcmp(t.lx, "field")) {
        classVarDeclar();
    } else if (!strcmp(t.lx, "constructor") || !strcmp(t.lx, "function") || !strcmp(t.lx, "method")) {
        subroutineDec();
    } else {
        ParseError(t, memberDeclarErr);
    }
}

void classVarDeclar() {
    Token t = GetNextToken();
    if (!strcmp(t.lx, "static") || !strcmp(t.lx, "field")) {
        ;
    } else {
        ParseError(t, classVarErr);
    }

    type();

    t = GetNextToken();
    if (t.tp == ID) {
        ;
    } else {
        ParseError(t, idExpected);
    }

    t = PeekNextToken();
    while (t.tp != EOFile && strcmp(t.lx, ";")) {
        t = GetNextToken();

        if (t.tp == SYMBOL && !strcmp(t.lx, ",")) {
            t = GetNextToken();
            if (t.tp == ID) {
                ;
            } else {
                ParseError(t, idExpected);
            }
        }
        t = PeekNextToken();
    }

    t = GetNextToken();
    if (t.tp == SYMBOL && !strcmp(t.lx, ";")) {
        ;
    } else {
        ParseError(t, semicolonExpected);
    }
}

void type() {
    Token t = GetNextToken();
    if (t.tp == RESWORD && (!strcmp(t.lx, "int") || !strcmp(t.lx, "char") || !strcmp(t.lx, "boolean"))) {
        ;
    } else if (t.tp == ID) {
        ;
    } else {
        ParseError(t, illegalType);
    }
}

void subroutineDec() {
    Token t = GetNextToken();
    if (t.tp == RESWORD && (!strcmp(t.lx, "constructor") || !strcmp(t.lx, "function") || !strcmp(t.lx, "method"))) {
        ;
    } else {
        ParseError(t, subroutineDeclarErr);
    }

    t = PeekNextToken();
    printf("subroutineDec: t.tp: %d, t.lx: %s\n", t.tp, t.lx);
    if (t.tp == RESWORD && (!strcmp(t.lx, "int") || !strcmp(t.lx, "char") || !strcmp(t.lx, "boolean")) || t.tp == ID) {
        printf("1\n");
        type();
    } else if (t.tp == RESWORD && !strcmp(t.lx, "void")) {
        printf("2\n");
        t = GetNextToken();  // not sure
        ;
    } else {
        printf("3\n");
        ParseError(t, illegalType);
    }

    printf("4\n");

    t = GetNextToken();
    if (t.tp == ID) {
        ;
    } else {
        ParseError(t, idExpected);
    }

    printf("5\n");

    t = GetNextToken();
    if (t.tp == SYMBOL && !strcmp(t.lx, "(")) {
        ;
    } else {
        ParseError(t, openParenExpected);
    }

    printf("6\n");
    t = PeekNextToken();
    if (t.tp != EOFile && strcmp(t.lx, ")")) {
        parameterList();
    }

    // parameterList();

    printf("7\n");

    t = GetNextToken();
    if (t.tp == SYMBOL && !strcmp(t.lx, ")")) {
        ;
    } else {
        ParseError(t, closeParenExpected);
    }

    printf("8\n");

    subroutineBody();
}

void parameterList() {
    printf("123\n");
    type();

    printf("456\n");
    Token t = GetNextToken();
    if (t.tp == ID) {
        ;
    } else {
        ParseError(t, idExpected);
    }

    printf("789\n");

    t = PeekNextToken();
    while (t.tp != EOFile && strcmp(t.lx, ")")) {
        t = GetNextToken();

        if (t.tp == SYMBOL && !strcmp(t.lx, ",")) {
            type();
            t = GetNextToken();
            if (t.tp == ID) {
                ;
            } else {
                ParseError(t, idExpected);
            }
        }
        t = PeekNextToken();
    }
}

void subroutineBody() {
    Token t = GetNextToken();
    if (t.tp == SYMBOL && !strcmp(t.lx, "{")) {
        ;
    } else {
        ParseError(t, openBraceExpected);
    }

    t = PeekNextToken();
    while (t.tp != EOFile && strcmp(t.lx, "}")) {
        stmt();
        t = PeekNextToken();
    }

    t = GetNextToken();
    if (t.tp == SYMBOL && !strcmp(t.lx, "}")) {
        ;
    } else {
        ParseError(t, closeBraceExpected);
    }
}

void stmt() {
    Token t = PeekNextToken();
    printf("fdakjlfadskjlfdsjlk\n");
    if (!strcmp(t.lx, "var")) {
        printf("1\n");
        varDeclarStmt();
    } else if (!strcmp(t.lx, "let")) {
        printf("2\n");
        letStmt();
    } else if (!strcmp(t.lx, "if")) {
        printf("3\n");
        ifStmt();
    } else if (!strcmp(t.lx, "while")) {
        printf("651651651\n");
        whileStmt();
        printf("1236dsafdsaf\n");
    } else if (!strcmp(t.lx, "do")) {
        printf("4\n");
        doStmt();
    } else if (!strcmp(t.lx, "return")) {
        printf("5\n");
        returnStmt();
    } else {
        ParseError(t, syntaxError);
    }
}

void varDeclarStmt() {
    Token t = GetNextToken();
    if (!strcmp(t.lx, "var")) {
        ;
    } else {
        ParseError(t, syntaxError);
    }

    type();

    t = GetNextToken();
    if (t.tp == ID) {
        ;
    } else {
        ParseError(t, idExpected);
    }

    t = PeekNextToken();
    while (t.tp != EOFile && strcmp(t.lx, ";")) {
        t = GetNextToken();

        if (t.tp == SYMBOL && !strcmp(t.lx, ",")) {
            t = GetNextToken();
            if (t.tp == ID) {
                ;
            } else {
                ParseError(t, idExpected);
            }
        }
        t = PeekNextToken();
    }

    t = GetNextToken();
    if (t.tp == SYMBOL && !strcmp(t.lx, ";")) {
        ;
    } else {
        ParseError(t, semicolonExpected);
    }
}

void letStmt() {
    Token t = GetNextToken();
    if (!strcmp(t.lx, "let")) {
        ;
    } else {
        ParseError(t, syntaxError);
    }

    t = GetNextToken();
    if (t.tp == ID) {
        ;
    } else {
        ParseError(t, idExpected);
    }

    t = PeekNextToken();
    if (t.tp != EOFile && strcmp(t.lx, "=")) {
        t = GetNextToken();

        if (t.tp == SYMBOL && !strcmp(t.lx, "[")) {
            expr();
            t = GetNextToken();
            if (t.tp == SYMBOL && !strcmp(t.lx, "]")) {
                ;
            } else {
                ParseError(t, closeParenExpected);
            }
        } else {
            ParseError(t, openParenExpected);
        }
    }

    t = GetNextToken();
    if (t.tp == SYMBOL && !strcmp(t.lx, "=")) {
        ;
    } else {
        ParseError(t, equalExpected);
    }

    printf("5544\n");
    expr();
    printf("afds3\n");

    t = GetNextToken();
    if (t.tp == SYMBOL && !strcmp(t.lx, ";")) {
        ;
    } else {
        ParseError(t, semicolonExpected);
    }
}

void ifStmt() {
    Token t = GetNextToken();
    if (!strcmp(t.lx, "if")) {
        ;
    } else {
        ParseError(t, syntaxError);
    }

    t = GetNextToken();
    if (t.tp == SYMBOL && !strcmp(t.lx, "(")) {
        ;
    } else {
        ParseError(t, openParenExpected);
    }

    expr();

    t = GetNextToken();
    if (t.tp == SYMBOL && !strcmp(t.lx, ")")) {
        ;
    } else {
        ParseError(t, closeParenExpected);
    }

    t = GetNextToken();
    if (t.tp == SYMBOL && !strcmp(t.lx, "{")) {
        ;
    } else {
        ParseError(t, openBraceExpected);
    }

    t = PeekNextToken();
    while (t.tp != EOFile && strcmp(t.lx, "}")) {
        stmt();
        t = PeekNextToken();
    }

    t = GetNextToken();
    if (t.tp == SYMBOL && !strcmp(t.lx, "}")) {
        ;
    } else {
        ParseError(t, closeBraceExpected);
    }

    t = PeekNextToken();
    if (!strcmp(t.lx, "else")) {
        t = GetNextToken();
        if (t.tp == RESWORD && !strcmp(t.lx, "else")) {
            ;
        } else {
            ParseError(t, syntaxError);
        }

        t = GetNextToken();
        if (t.tp == SYMBOL && !strcmp(t.lx, "{")) {
            ;
        } else {
            ParseError(t, openBraceExpected);
        }

        t = PeekNextToken();
        while (t.tp != EOFile && strcmp(t.lx, "}")) {
            stmt();
            t = PeekNextToken();
        }

        t = GetNextToken();
        if (t.tp == SYMBOL && !strcmp(t.lx, "}")) {
            ;
        } else {
            ParseError(t, closeBraceExpected);
        }
    }
}

void whileStmt() {
    Token t = GetNextToken();
    printf("hasdfkhjasdfjkadfsjgjlgdfs\n");
    if (!strcmp(t.lx, "while")) {
        ;
    } else {
        ParseError(t, syntaxError);
    }

    printf("148978fsa978\n");

    t = GetNextToken();
    if (t.tp == SYMBOL && !strcmp(t.lx, "(")) {
        ;
    } else {
        ParseError(t, openParenExpected);
    }

    printf("kjff3ksfdajkl\n");
    expr();

    t = GetNextToken();
    printf("asfdkjldfsaljkdf\n");
    if (t.tp == SYMBOL && !strcmp(t.lx, ")")) {
        ;
    } else {
        ParseError(t, closeParenExpected);
    }

    t = GetNextToken();
    if (t.tp == SYMBOL && !strcmp(t.lx, "{")) {
        ;
    } else {
        ParseError(t, openBraceExpected);
    }

    t = PeekNextToken();
    while (t.tp != EOFile && strcmp(t.lx, "}")) {
        stmt();
        t = PeekNextToken();
    }

    t = GetNextToken();
    if (t.tp == SYMBOL && !strcmp(t.lx, "}")) {
        ;
    } else {
        ParseError(t, closeBraceExpected);
    }
}

void doStmt() {
    Token t = GetNextToken();
    if (!strcmp(t.lx, "do")) {
        ;
    } else {
        ParseError(t, syntaxError);
    }

    subroutineCall();

    t = GetNextToken();
    if (t.tp == SYMBOL && !strcmp(t.lx, ";")) {
        ;
    } else {
        ParseError(t, semicolonExpected);
    }
}

void subroutineCall() {
    Token t = GetNextToken();
    if (t.tp == ID) {
        ;
    } else {
        ParseError(t, idExpected);
    }

    t = PeekNextToken();
    if (!strcmp(t.lx, ".")) {
        t = GetNextToken();
        if (t.tp == SYMBOL && !strcmp(t.lx, ".")) {
            ;
        } else {
            ParseError(t, syntaxError);
        }

        t = GetNextToken();
        if (t.tp == ID) {
            ;
        } else {
            ParseError(t, idExpected);
        }
    }

    t = GetNextToken();
    if (t.tp == SYMBOL && !strcmp(t.lx, "(")) {
        ;
    } else {
        ParseError(t, openParenExpected);
    }

    exprList();

    t = GetNextToken();
    if (t.tp == SYMBOL && !strcmp(t.lx, ")")) {
        ;
    } else {
        ParseError(t, closeParenExpected);
    }
}

void exprList() {
    expr();

    Token t = PeekNextToken();
    while (t.tp != EOFile && strcmp(t.lx, ")")) {
        t = GetNextToken();

        if (t.tp == SYMBOL && !strcmp(t.lx, ",")) {
            expr();
        }
        t = PeekNextToken();
    }
}

void returnStmt() {
    Token t = GetNextToken();
    if (!strcmp(t.lx, "return")) {
        ;
    } else {
        ParseError(t, syntaxError);
    }

    t = PeekNextToken();
    if (t.tp != EOFile && strcmp(t.lx, ";")) {
        expr();
    }

    t = GetNextToken();
    if (t.tp == SYMBOL && !strcmp(t.lx, ";")) {
        ;
    } else {
        ParseError(t, semicolonExpected);
    }
}

void expr() {
    relationalExpr();

    Token t = PeekNextToken();
    if (!strcmp(t.lx, "&") || !strcmp(t.lx, "|")) {
        t = GetNextToken();
        relationalExpr();
    }
}

void relationalExpr() {
    arithExpr();

    Token t = PeekNextToken();
    while (t.tp != EOFile) {
        if (!strcmp(t.lx, "<") || !strcmp(t.lx, ">") || !strcmp(t.lx, "=")) {
            t = GetNextToken();
            arithExpr();
        } else {
            ParseError(t, syntaxError);
        }
    }
}

void arithExpr() {
    term();

    Token t = PeekNextToken();
    while (t.tp != EOFile) {
        t = GetNextToken();
        if (!strcmp(t.lx, "+") || !strcmp(t.lx, "-")) {
            term();
        } else {
            ParseError(t, syntaxError);
        }
    }
}

void term() {
    factor();

    Token t = PeekNextToken();
    while (t.tp != EOFile) {
        t = GetNextToken();
        if (!strcmp(t.lx, "*") || !strcmp(t.lx, "/")) {
            factor();
        } else {
            ParseError(t, syntaxError);
        }
    }
}

void factor() {
    Token t = PeekNextToken();
    if (t.tp == SYMBOL && (!strcmp(t.lx, "-") || !strcmp(t.lx, "~"))) {
        t = GetNextToken();
        factor();
    } else if (t.tp == INT || t.tp == ID || t.tp == STRING || t.tp == RESWORD && (!strcmp(t.lx, "true") || !strcmp(t.lx, "false") || !strcmp(t.lx, "null") || !strcmp(t.lx, "this"))) {
        operand();
    }
}

void operand() {
    Token t = GetNextToken();
    if (t.tp == INT || t.tp == STRING || t.tp == RESWORD && (!strcmp(t.lx, "true") || !strcmp(t.lx, "false") || !strcmp(t.lx, "null") || !strcmp(t.lx, "this"))) {
        ;
    } else if (t.tp == ID) {
        t = PeekNextToken();
        if (!strcmp(t.lx, ".")) {
            t = GetNextToken();
            t = GetNextToken();
            if (t.tp == ID) {
                ;
            } else {
                ParseError(t, idExpected);
            }
            t = PeekNextToken();
        }
        if (!strcmp(t.lx, "[")) {
            t = GetNextToken();
            expr();
            t = GetNextToken();
            if (t.tp == SYMBOL && !strcmp(t.lx, "]")) {
                ;
            } else {
                ParseError(t, closeBracketExpected);
            }
        } else if (!strcmp(t.lx, "(")) {
            t = GetNextToken();
            exprList();
            t = GetNextToken();
            if (t.tp == SYMBOL && !strcmp(t.lx, ")")) {
                ;
            } else {
                ParseError(t, closeParenExpected);
            }
        }
    } else if (t.tp == SYMBOL && !strcmp(t.lx, "(")) {
        expr();
        t = GetNextToken();
        if (t.tp == SYMBOL && !strcmp(t.lx, ")")) {
            ;
        } else {
            ParseError(t, closeParenExpected);
        }
    }
}

int InitParser(char* file_name) {
    f = fopen(file_name, "r");
    if (f == 0) {
        return 0;
    }

    return 1;
}

ParserInfo Parse() {
    ParserInfo pi;

    // implement the function

    Token t = GetNextToken();

    if (t.tp == RESWORD && !strcmp(t.lx, "class")) {
        ;
    } else {
        ParseError(t, classExpected);
    }

    t = GetNextToken();
    if (t.tp == ID) {
        ;
    } else {
        ParseError(t, idExpected);
    }

    t = GetNextToken();
    if (t.tp == SYMBOL && !strcmp(t.lx, "{")) {
        ;
    } else {
        ParseError(t, openBraceExpected);
    }

    t = PeekNextToken();
    while (t.tp != EOFile && strcmp(t.lx, "}")) {
        memberDeclar();
        t = PeekNextToken();
    }

    t = GetNextToken();
    if (t.tp == SYMBOL && !strcmp(t.lx, "}")) {
        ;
    } else {
        ParseError(t, closeBraceExpected);
    }

    t = GetNextToken();
    if (t.tp == EOFile) {
        ;
    } else {
        ParseError(t, syntaxError);
    }

    pi.er = none;
    return pi;
}

int StopParser() {
    if (f != 0) {
        fclose(f);

        return 1;
    }

    return 0;
}

#ifndef TEST_PARSER
int main(int argc, char* argv[]) {
    InitParser(argv[1]);
    ParserInfo pi = Parse();

    return 1;
}
#endif
