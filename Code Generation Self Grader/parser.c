#include "parser.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lexer.h"
#include "symbols.h"

// you can declare prototypes of parser functions below
FILE* f1;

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

Kinds getKind(char* lexeme) {
    if (!strcmp(lexeme, "static")) {
        return staticKind;
    } else if (!strcmp(lexeme, "field")) {
        return fieldKind;
    } else if (!strcmp(lexeme, "constructor") || !strcmp(lexeme, "function") || !strcmp(lexeme, "method")) {
        return subroutineType;
    }

    return noneKind;
}

Type getType(char* lexeme) {
    Type t;
    if (!strcmp(lexeme, "int")) {
        t.type = intType;
        strcpy(t.name, "int");
    } else if (!strcmp(lexeme, "char")) {
        t.type = charType;
        strcpy(t.name, "char");
    } else if (!strcmp(lexeme, "boolean")) {
        t.type = booleanType;
        strcpy(t.name, "boolean");
    } else if (!strcmp(lexeme, "void")) {
        t.type = voidType;
        strcpy(t.name, "void");
    } else {
        t.type = classType;
        strcpy(t.name, lexeme);
    }
    return t;
}

ParserInfo memberDeclar(char* className) {
    // printf("memberDeclar\n");
    Token t = PeekNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (!strcmp(t.lx, "static") || !strcmp(t.lx, "field")) {
        return classVarDeclar(className);
    } else if (!strcmp(t.lx, "constructor") || !strcmp(t.lx, "function") || !strcmp(t.lx, "method")) {
        return subroutineDec(className);
    } else {
        return ParseError(t, memberDeclarErr);
    }
}

ParserInfo classVarDeclar(char* className) {
    // printf("classVarDeclar\n");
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

    Kinds kind = getKind(t.lx);

    pi = type();
    if (pi.er != none) {
        return pi;
    }

    Type type = getType(pi.tk.lx);
    if (type.type == classType) {
        InsertMethodToBeChecked(pi.tk, "");
    }

    t = GetNextToken();
    if (t.tp == ID) {
        ;
    } else {
        return ParseError(t, idExpected);
    }

    if (FindClassSymbol(t.lx, className) != -1) {
        return ParseError(t, redecIdentifier);
    }

    InsertClassSymbol(t.lx, type.name, kind, className);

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

            if (FindClassSymbol(t.lx, className) != -1) {
                return ParseError(t, redecIdentifier);
            }

            InsertClassSymbol(t.lx, type.name, kind, className);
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

ParserInfo subroutineDec(char* className) {
    // printf("subroutineDec\n");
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

    Kinds kind = getKind(t.lx);

    t = PeekNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }

    Type Type;
    if (t.tp == RESWORD && (!strcmp(t.lx, "int") || !strcmp(t.lx, "char") || !strcmp(t.lx, "boolean")) || t.tp == ID) {
        pi = type();
        if (pi.er != none) {
            return pi;
        }

        Type = getType(t.lx);

    } else if (t.tp == RESWORD && !strcmp(t.lx, "void")) {
        t = GetNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }

        Type.type = voidType;
        strcpy(Type.name, "void");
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

    if (FindClassSymbol(t.lx, className) != -1) {
        return ParseError(t, redecIdentifier);
    }

    InsertClassSymbol(t.lx, Type.name, kind, className);
    InsertMethod(t.lx, className);

    char methodName[128];
    strcpy(methodName, t.lx);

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
        pi = parameterList(methodName, className);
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

    return subroutineBody(methodName, className);
}

ParserInfo parameterList(char* methodName, char* className) {
    ParserInfo pi;
    pi = type();
    if (pi.er != none) {
        return pi;
    }

    Type Type = getType(pi.tk.lx);
    Kinds kind = argKind;

    Token t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == ID) {
        ;
    } else {
        return ParseError(t, idExpected);
    }

    if (FindMethodSymbol(t.lx, methodName, className) != -1) {
        return ParseError(t, redecIdentifier);
    }

    InsertMethodSymbol(className, t.lx, Type.name, kind);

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

        if (FindMethodSymbol(t.lx, methodName, className) != -1) {
            return ParseError(t, redecIdentifier);
        }

        InsertMethodSymbol(className, t.lx, Type.name, kind);

        t = PeekNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
    }

    return ParseError(t, none);
}

ParserInfo subroutineBody(char* methodName, char* className) {
    // printf("subroutineBody\n");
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
        pi = stmt(methodName, className);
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

ParserInfo stmt(char* methodName, char* className) {
    // printf("stmt\n");
    Token t = PeekNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (!strcmp(t.lx, "var")) {
        return varDeclarStmt(methodName, className);
    } else if (!strcmp(t.lx, "let")) {
        return letStmt(methodName, className);
    } else if (!strcmp(t.lx, "if")) {
        return ifStmt(methodName, className);
    } else if (!strcmp(t.lx, "while")) {
        return whileStmt(methodName, className);
    } else if (!strcmp(t.lx, "do")) {
        return doStmt(methodName, className);
    } else if (!strcmp(t.lx, "return")) {
        return returnStmt(methodName, className);
    } else {
        return ParseError(t, syntaxError);
    }
}

ParserInfo varDeclarStmt(char* methodName, char* className) {
    // printf("varDeclarStmt\n");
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

    Kinds kind = varKind;

    pi = type();
    if (pi.er != none) {
        return pi;
    }

    Type Type = getType(pi.tk.lx);

    t = GetNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    if (t.tp == ID) {
        ;
    } else {
        return ParseError(t, idExpected);
    }

    if (FindMethodSymbol(t.lx, methodName, className) != -1) {
        return ParseError(t, redecIdentifier);
    }
    InsertMethodSymbol(className, t.lx, Type.name, kind);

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

            if (FindMethodSymbol(t.lx, methodName, className) != -1) {
                return ParseError(t, redecIdentifier);
            }

            InsertMethodSymbol(className, t.lx, Type.name, kind);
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

ParserInfo letStmt(char* methodName, char* className) {
    // printf("letStmt\n");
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

    if (FindMethodSymbol(t.lx, methodName, className) == -1 && FindClassSymbol(t.lx, className) == -1) {
        return ParseError(t, undecIdentifier);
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
        pi = expr(methodName, className);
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

    pi = expr(methodName, className);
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

ParserInfo ifStmt(char* methodName, char* className) {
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

    pi = expr(methodName, className);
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
        pi = stmt(methodName, className);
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
            pi = stmt(methodName, className);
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

ParserInfo whileStmt(char* methodName, char* className) {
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

    pi = expr(methodName, className);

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
        pi = stmt(methodName, className);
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

ParserInfo doStmt(char* methodName, char* className) {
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

    pi = subroutineCall(methodName, className);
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

ParserInfo subroutineCall(char* methodName, char* className) {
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

    // InsertMethodToBeChecked(t, className); // original
    if (FindMethodSymbol(t.lx, methodName, className) == -1 && FindClassSymbol(t.lx, className) == -1) {
        InsertMethodToBeChecked(t, className);
    }
    // till here

    char toBeCheckedClassName[128];
    // strcpy(toBeCheckedClassName, t.lx);
    strcpy(toBeCheckedClassName, getSymbolType(t.lx, methodName, className));

    if (FindClassSymbol(t.lx, className) == -1) {
        strcpy(toBeCheckedClassName, getSymbolType(t.lx, methodName, className));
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

        InsertMethodToBeChecked(t, toBeCheckedClassName);

        // if (FindMethodSymbol(t.lx, methodName, className) == -1 && FindClassSymbol(t.lx, className) == -1) {
        //     return ParseError(t, undecIdentifier);
        // }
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
    pi = exprList(methodName, className);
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

ParserInfo exprList(char* methodName, char* className) {
    ParserInfo pi;
    pi = expr(methodName, className);
    Token t = PeekNextToken();
    if (t.tp == ERR) {
        return ParseError(t, lexerErr);
    }
    while (!strcmp(t.lx, ",")) {
        t = GetNextToken();
        if (t.tp == ERR) {
            return ParseError(t, lexerErr);
        }
        pi = expr(methodName, className);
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

ParserInfo returnStmt(char* methodName, char* className) {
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
        pi = expr(methodName, className);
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

ParserInfo expr(char* methodName, char* className) {
    ParserInfo pi;
    pi = relationalExpr(methodName, className);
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
        pi = relationalExpr(methodName, className);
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

ParserInfo relationalExpr(char* methodName, char* className) {
    ParserInfo pi;
    pi = arithExpr(methodName, className);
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
        pi = arithExpr(methodName, className);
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

ParserInfo arithExpr(char* methodName, char* className) {
    ParserInfo pi;
    pi = term(methodName, className);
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
        pi = term(methodName, className);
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

ParserInfo term(char* methodName, char* className) {
    ParserInfo pi;
    pi = factor(methodName, className);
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
        pi = factor(methodName, className);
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

ParserInfo factor(char* methodName, char* className) {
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
        pi = operand(methodName, className);
        if (pi.er != none) {
            return pi;
        }
    } else {
        pi = operand(methodName, className);
        if (pi.er != none) {
            return pi;
        }
    }
    return ParseError(t, none);
}

ParserInfo operand(char* methodName, char* className) {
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

        char methodToBeCheckedClassName[128];
        if (FindMethodSymbol(t.lx, methodName, className) == -1 && FindClassSymbol(t.lx, className) == -1) {
            // return ParseError(t, undecIdentifier);
            InsertMethodToBeChecked(t, "");
            strcpy(methodToBeCheckedClassName, t.lx);
        } else {
            strcpy(methodToBeCheckedClassName, getSymbolType(t.lx, methodName, className));
        }

        // strcpy(methodToBeCheckedClassName, getSymbolType(t.lx, methodName, className));
        // printf("methodName: %s\n", methodName);
        // printf("className: %s\n", className);
        // printf("methodToBeCheckedClassName: %s\n", methodToBeCheckedClassName);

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

            // if (!strcmp(t.lx, "appendChar")) {
            //     printf("entered\n");
            //     printf("methodToBeCheckedClassName: %s\n", methodToBeCheckedClassName);
            // }

            InsertMethodToBeChecked(t, methodToBeCheckedClassName);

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
            expr(methodName, className);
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
            exprList(methodName, className);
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
        expr(methodName, className);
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
    f1 = fopen(file_name, "r");
    if (f1 == 0) {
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

    char className[128];
    strcpy(className, t.lx);

    if (FindClass(className) != -1) {
        return ParseError(t, redecIdentifier);
    }

    InsertClass(className);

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
        pi = memberDeclar(className);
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
    if (f1 != 0) {
        fclose(f1);

        return 1;
    }

    return 0;
}

// #ifndef TEST_PARSER
// int main(int argc, char* argv[]) {
//     InitParser(argv[1]);
//     ParserInfo pi = Parse();

//     return 1;
// }
// #endif
