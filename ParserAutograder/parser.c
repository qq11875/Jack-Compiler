#include "parser.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lexer.h"

// you can declare prototypes of parser functions below
FILE* f;

ParserInfo ParseError(Token t, SyntaxErrors error) {
    return (ParserInfo){error, t};
}

ParserInfo memberDeclar();
ParserInfo classVarDeclar();
ParserInfo type();
ParserInfo subroutineDec();
ParserInfo parameterList();
ParserInfo subroutineBody();
ParserInfo stmt();
ParserInfo varDeclarStmt();
ParserInfo letStmt();
ParserInfo ifStmt();
ParserInfo whileStmt();
ParserInfo doStmt();
ParserInfo subroutineCall();
ParserInfo exprList();
ParserInfo returnStmt();
ParserInfo expr();
ParserInfo relationalExpr();
ParserInfo arithExpr();
ParserInfo term();
ParserInfo factor();
ParserInfo operand();

ParserInfo memberDeclar() {
    Token t = PeekNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (!strcmp(t.lx, "static") || !strcmp(t.lx, "field")) {
        return classVarDeclar();
    } else if (!strcmp(t.lx, "constructor") || !strcmp(t.lx, "function") || !strcmp(t.lx, "method")) {
        return subroutineDec();
    } else {
        return ParseError(t, memberDeclarErr);
    }
}

ParserInfo classVarDeclar() {
    ParserInfo pi;
    Token t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (!strcmp(t.lx, "static") || !strcmp(t.lx, "field")) {
        ;
    } else {
        return ParseError(t, classVarErr);
    }

    pi = type();
    if (pi.er != none) {
        return pi;
    }

    t = GetNextToken();
    if (t.tp == ID) {
        ;
    } else {
        return ParseError(t, idExpected);
    }

    t = PeekNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    while (t.tp != EOFile && strcmp(t.lx, ";")) {
        t = GetNextToken();

        if (t.tp == SYMBOL && !strcmp(t.lx, ",")) {
            t = GetNextToken();
            if (t.tp == ID) {
                ;
            } else {
                return ParseError(t, idExpected);
            }
        }
        t = PeekNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
    }

    t = GetNextToken();
    if (t.tp == SYMBOL && !strcmp(t.lx, ";")) {
        ;
    } else {
        return ParseError(t, semicolonExpected);
    }
    return ParseError(t, none);
}

ParserInfo type() {
    Token t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == RESWORD && (!strcmp(t.lx, "int") || !strcmp(t.lx, "char") || !strcmp(t.lx, "boolean"))) {
        ;
    } else if (t.tp == ID) {
        ;
    } else {
        return ParseError(t, illegalType);
    }
    return ParseError(t, none);
}

ParserInfo subroutineDec() {
    ParserInfo pi;
    Token t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == RESWORD && (!strcmp(t.lx, "constructor") || !strcmp(t.lx, "function") || !strcmp(t.lx, "method"))) {
        ;
    } else {
        return ParseError(t, subroutineDeclarErr);
    }

    t = PeekNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }

    if (t.tp == RESWORD && (!strcmp(t.lx, "int") || !strcmp(t.lx, "char") || !strcmp(t.lx, "boolean")) || t.tp == ID) {
        pi = type();
        if (pi.er != none) {
            return pi;
        }
    } else if (t.tp == RESWORD && !strcmp(t.lx, "void")) {
        t = GetNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
    } else {
        return ParseError(t, illegalType);
    }

    t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == ID) {
        ;
    } else {
        return ParseError(t, idExpected);
    }

    t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == SYMBOL && !strcmp(t.lx, "(")) {
        ;
    } else {
        return ParseError(t, openParenExpected);
    }

    t = PeekNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (!strcmp(t.lx, "int") || !strcmp(t.lx, "char") || !strcmp(t.lx, "boolean") || t.tp == ID) {
        pi = parameterList();
        if (pi.er != none) {
            return pi;
        }
    }

    t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == SYMBOL && !strcmp(t.lx, ")")) {
        ;
    } else {
        return ParseError(t, closeParenExpected);
    }

    return subroutineBody();
}

ParserInfo parameterList() {
    ParserInfo pi;
    pi = type();
    if (pi.er != none) {
        return pi;
    }

    Token t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == ID) {
        ;
    } else {
        return ParseError(t, idExpected);
    }

    t = PeekNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    while (!strcmp(t.lx, ",")) {
        t = GetNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
        pi = type();
        if (pi.er != none) {
            return pi;
        }

        t = GetNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
        if (t.tp == ID) {
            ;
        } else {
            return ParseError(t, idExpected);
        }

        t = PeekNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
    }

    return ParseError(t, none);
}

ParserInfo subroutineBody() {
    ParserInfo pi;
    Token t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == SYMBOL && !strcmp(t.lx, "{")) {
        ;
    } else {
        return ParseError(t, openBraceExpected);
    }
    t = PeekNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    while (t.tp != EOFile && strcmp(t.lx, "}")) {
        pi = stmt();
        if (pi.er != none) {
            return pi;
        }
        t = PeekNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
    }
    t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == SYMBOL && !strcmp(t.lx, "}")) {
        ;
    } else {
        return ParseError(t, closeBraceExpected);
    }
    return ParseError(t, none);
}

ParserInfo stmt() {
    Token t = PeekNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (!strcmp(t.lx, "var")) {
        return varDeclarStmt();
    } else if (!strcmp(t.lx, "let")) {
        return letStmt();
    } else if (!strcmp(t.lx, "if")) {
        return ifStmt();
    } else if (!strcmp(t.lx, "while")) {
        return whileStmt();
    } else if (!strcmp(t.lx, "do")) {
        return doStmt();
    } else if (!strcmp(t.lx, "return")) {
        return returnStmt();
    } else {
        return ParseError(t, syntaxError);
    }
}

ParserInfo varDeclarStmt() {
    ParserInfo pi;
    Token t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (!strcmp(t.lx, "var")) {
        ;
    } else {
        return ParseError(t, syntaxError);
    }

    pi = type();
    if (pi.er != none) {
        return pi;
    }

    t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == ID) {
        ;
    } else {
        return ParseError(t, idExpected);
    }

    t = PeekNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    while (t.tp != EOFile && strcmp(t.lx, ";")) {
        t = GetNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }

        if (t.tp == SYMBOL && !strcmp(t.lx, ",")) {
            t = GetNextToken();
            if (t.tp == ERR) {
                return ParseError(t, lexerErr);
            }
            if (t.tp == ID) {
                ;
            } else {
                return ParseError(t, idExpected);
            }
        }
        t = PeekNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
    }

    t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == SYMBOL && !strcmp(t.lx, ";")) {
        ;
    } else {
        return ParseError(t, semicolonExpected);
    }
    return ParseError(t, none);
}

ParserInfo letStmt() {
    ParserInfo pi;
    Token t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (!strcmp(t.lx, "let")) {
        ;
    } else {
        return ParseError(t, syntaxError);
    }

    t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == ID) {
        ;
    } else {
        return ParseError(t, idExpected);
    }

    t = PeekNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (!strcmp(t.lx, "[")) {
        t = GetNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
        pi = expr();
        if (pi.er != none) {
            return pi;
        }
        t = GetNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
        if (t.tp == SYMBOL && !strcmp(t.lx, "]")) {
            ;
        } else {
            return ParseError(t, closeBracketExpected);
        }
    }

    t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == SYMBOL && !strcmp(t.lx, "=")) {
        ;
    } else {
        return ParseError(t, equalExpected);
    }

    pi = expr();
    if (pi.er != none) {
        return pi;
    }

    t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == SYMBOL && !strcmp(t.lx, ";")) {
        ;
    } else {
        return ParseError(t, semicolonExpected);
    }
    return ParseError(t, none);
}

ParserInfo ifStmt() {
    ParserInfo pi;
    Token t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (!strcmp(t.lx, "if")) {
        ;
    } else {
        return ParseError(t, syntaxError);
    }

    t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == SYMBOL && !strcmp(t.lx, "(")) {
        ;
    } else {
        return ParseError(t, openParenExpected);
    }

    pi = expr();
    if (pi.er != none) {
        return pi;
    }

    t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == SYMBOL && !strcmp(t.lx, ")")) {
        ;
    } else {
        return ParseError(t, closeParenExpected);
    }

    t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == SYMBOL && !strcmp(t.lx, "{")) {
        ;
    } else {
        return ParseError(t, openBraceExpected);
    }

    t = PeekNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    while (t.tp != EOFile && strcmp(t.lx, "}")) {
        pi = stmt();
        if (pi.er != none) {
            return pi;
        }
        t = PeekNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
    }

    t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == SYMBOL && !strcmp(t.lx, "}")) {
        ;
    } else {
        return ParseError(t, closeBraceExpected);
    }

    t = PeekNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (!strcmp(t.lx, "else")) {
        t = GetNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
        if (t.tp == RESWORD && !strcmp(t.lx, "else")) {
            ;
        } else {
            return ParseError(t, syntaxError);
        }

        t = GetNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
        if (t.tp == SYMBOL && !strcmp(t.lx, "{")) {
            ;
        } else {
            return ParseError(t, openBraceExpected);
        }

        t = PeekNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
        while (t.tp != EOFile && strcmp(t.lx, "}")) {
            pi = stmt();
            if (pi.er != none) {
                return pi;
            }
            t = PeekNextToken();
            if (t.tp == ERR) {
                return ParseError(t, lexerErr);
            }
        }

        t = GetNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
        if (t.tp == SYMBOL && !strcmp(t.lx, "}")) {
            ;
        } else {
            return ParseError(t, closeBraceExpected);
        }
    }
    return ParseError(t, none);
}

ParserInfo whileStmt() {
    ParserInfo pi;
    Token t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (!strcmp(t.lx, "while")) {
        ;
    } else {
        return ParseError(t, syntaxError);
    }

    t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == SYMBOL && !strcmp(t.lx, "(")) {
        ;
    } else {
        return ParseError(t, openParenExpected);
    }

    pi = expr();

    t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == SYMBOL && !strcmp(t.lx, ")")) {
        ;
    } else {
        return ParseError(t, closeParenExpected);
    }

    t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == SYMBOL && !strcmp(t.lx, "{")) {
        ;
    } else {
        return ParseError(t, openBraceExpected);
    }

    t = PeekNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    while (t.tp != EOFile && strcmp(t.lx, "}")) {
        pi = stmt();
        if (pi.er != none) {
            return pi;
        }
        t = PeekNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
    }

    t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == SYMBOL && !strcmp(t.lx, "}")) {
        ;
    } else {
        return ParseError(t, closeBraceExpected);
    }
    return ParseError(t, none);
}

ParserInfo doStmt() {
    ParserInfo pi;
    Token t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (!strcmp(t.lx, "do")) {
        ;
    } else {
        return ParseError(t, syntaxError);
    }

    pi = subroutineCall();
    if (pi.er != none) {
        return pi;
    }

    t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == SYMBOL && !strcmp(t.lx, ";")) {
        ;
    } else {
        return ParseError(t, semicolonExpected);
    }
    return ParseError(t, none);
}

ParserInfo subroutineCall() {
    ParserInfo pi;
    Token t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == ID) {
        ;
    } else {
        return ParseError(t, idExpected);
    }

    t = PeekNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (!strcmp(t.lx, ".")) {
        t = GetNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
        if (t.tp == SYMBOL && !strcmp(t.lx, ".")) {
            ;
        } else {
            return ParseError(t, syntaxError);
        }

        t = GetNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
        if (t.tp == ID) {
            ;
        } else {
            return ParseError(t, idExpected);
        }
    }

    t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == SYMBOL && !strcmp(t.lx, "(")) {
        ;
    } else {
        return ParseError(t, openParenExpected);
    }
    pi = exprList();
    if (pi.er != none) {
        return pi;
    }
    t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == SYMBOL && !strcmp(t.lx, ")")) {
        ;
    } else {
        return ParseError(t, closeParenExpected);
    }
    return ParseError(t, none);
}

ParserInfo exprList() {
    ParserInfo pi;
    pi = expr();
    Token t = PeekNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    while (!strcmp(t.lx, ",")) {
        t = GetNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
        pi = expr();
        if (pi.er != none) {
            return pi;
        }
        t = PeekNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
    }
    return ParseError(t, none);
}

ParserInfo returnStmt() {
    ParserInfo pi;
    Token t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (!strcmp(t.lx, "return")) {
        ;
    } else {
        return ParseError(t, syntaxError);
    }

    t = PeekNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (!strcmp(t.lx, "-") || !strcmp(t.lx, "~") || (t.tp == INT || t.tp == STRING || t.tp == RESWORD) && (!strcmp(t.lx, "true") || !strcmp(t.lx, "false") || !strcmp(t.lx, "null") || !strcmp(t.lx, "this")) || t.tp == ID || (t.tp == SYMBOL && !strcmp(t.lx, "("))) {
        pi = expr();
        if (pi.er != none) {
            return pi;
        }
    }

    t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == SYMBOL && !strcmp(t.lx, ";")) {
        ;
    } else {
        return ParseError(t, semicolonExpected);
    }
    return ParseError(t, none);
}

ParserInfo expr() {
    ParserInfo pi;
    pi = relationalExpr();
    if (pi.er != none) {
        return pi;
    }
    Token t = PeekNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (!strcmp(t.lx, "&") || !strcmp(t.lx, "|")) {
        t = GetNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
        pi = relationalExpr();
        if (pi.er != none) {
            return pi;
        }
        t = PeekNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
    }
    return ParseError(t, none);
}

ParserInfo relationalExpr() {
    ParserInfo pi;
    pi = arithExpr();
    if (pi.er != none) {
        return pi;
    }

    Token t = PeekNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    while (t.tp == SYMBOL && (!strcmp(t.lx, "<") || !strcmp(t.lx, ">") || !strcmp(t.lx, "="))) {
        t = GetNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
        pi = arithExpr();
        if (pi.er != none) {
            return pi;
        }
        t = PeekNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
    }
    return ParseError(t, none);
}

ParserInfo arithExpr() {
    ParserInfo pi;
    pi = term();
    if (pi.er != none) {
        return pi;
    }
    Token t = PeekNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    while (t.tp == SYMBOL && (!strcmp(t.lx, "+") || !strcmp(t.lx, "-"))) {
        t = GetNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
        pi = term();
        if (pi.er != none) {
            return pi;
        }
        t = PeekNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
    }
    return ParseError(t, none);
}

ParserInfo term() {
    ParserInfo pi;
    pi = factor();
    if (pi.er != none) {
        return pi;
    }

    Token t = PeekNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    while (t.tp == SYMBOL && (!strcmp(t.lx, "*") || !strcmp(t.lx, "/"))) {
        t = GetNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
        pi = factor();
        if (pi.er != none) {
            return pi;
        }
        t = PeekNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
    }
    return ParseError(t, none);
}

ParserInfo factor() {
    ParserInfo pi;
    Token t = PeekNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (!strcmp(t.lx, "-") || !strcmp(t.lx, "~")) {
        t = GetNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
        pi = operand();
        if (pi.er != none) {
            return pi;
        }
    } else {
        pi = operand();
        if (pi.er != none) {
            return pi;
        }
    }
    return ParseError(t, none);
}

ParserInfo operand() {
    Token t = PeekNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == INT || t.tp == STRING || t.tp == RESWORD && (!strcmp(t.lx, "true") || !strcmp(t.lx, "false") || !strcmp(t.lx, "null") || !strcmp(t.lx, "this"))) {
        t = GetNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
        return ParseError(t, none);
    } else if (t.tp == ID) {
        t = GetNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
        t = PeekNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
        if (!strcmp(t.lx, ".")) {
            t = GetNextToken();
            if (t.tp == ERR) {
                return ParseError(t, lexerErr);
            }
            t = GetNextToken();
            if (t.tp == ERR) {
                return ParseError(t, lexerErr);
            }
            if (t.tp == ID) {
                ;
            } else {
                return ParseError(t, idExpected);
            }
            t = PeekNextToken();
            if (t.tp == ERR) {
                return ParseError(t, lexerErr);
            }
        }
        if (!strcmp(t.lx, "[")) {
            t = GetNextToken();
            if (t.tp == ERR) {
                return ParseError(t, lexerErr);
            }
            expr();
            t = GetNextToken();
            if (t.tp == ERR) {
                return ParseError(t, lexerErr);
            }
            if (t.tp == SYMBOL && !strcmp(t.lx, "]")) {
                ;
            } else {
                return ParseError(t, closeBracketExpected);
            }
        } else if (!strcmp(t.lx, "(")) {
            t = GetNextToken();
            if (t.tp == ERR) {
                return ParseError(t, lexerErr);
            }
            exprList();
            t = GetNextToken();
            if (t.tp == ERR) {
                return ParseError(t, lexerErr);
            }
            if (t.tp == SYMBOL && !strcmp(t.lx, ")")) {
                ;
            } else {
                return ParseError(t, closeParenExpected);
            }
        }
        return ParseError(t, none);
    } else if (t.tp == SYMBOL && !strcmp(t.lx, "(")) {
        t = GetNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
        expr();
        t = GetNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
        if (t.tp == SYMBOL && !strcmp(t.lx, ")")) {
            ;
        } else {
            return ParseError(t, closeParenExpected);
        }
        return ParseError(t, none);
    }
    return ParseError(t, syntaxError);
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
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }

    if (t.tp == RESWORD && !strcmp(t.lx, "class")) {
        ;
    } else {
        return ParseError(t, classExpected);
    }

    t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == ID) {
        ;
    } else {
        return ParseError(t, idExpected);
    }

    t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == SYMBOL && !strcmp(t.lx, "{")) {
        ;
    } else {
        return ParseError(t, openBraceExpected);
    }

    t = PeekNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    while (t.tp != EOFile && strcmp(t.lx, "}")) {
        pi = memberDeclar();
        if (pi.er != none) {
            return pi;
        }
        t = PeekNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
    }

    t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == SYMBOL && !strcmp(t.lx, "}")) {
        ;
    } else {
        return ParseError(t, closeBraceExpected);
    }

    t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == EOFile) {
        ;
    } else {
        return ParseError(t, syntaxError);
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
