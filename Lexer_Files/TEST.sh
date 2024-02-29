cc -std=c99 lexer.c -o lexer

# ./lexer Ball.jack
# make clean
# make

./lexer test.txt

# All .jack files

# Ball.jack
# Empty.jack
# EofInComment.jack
# EofInStr.jack
# Fraction.jack
# IllegalSymbol.jack
# List.jack
# Main.jack
# NewLineInStr.jack
# OnlyComments.jack
# Square.jack
# SquareGame.jack


# Done

# ./lexer Ball.jack
# ./lexer Empty.jack
# ./lexer EofInComment.jack
# ./lexer EofInStr.jack
# ./lexer Fraction.jack
# ./lexer IllegalSymbol.jack
# ./lexer List.jack
# ./lexer Main.jack
# ./lexer NewLineInStr.jack
# ./lexer OnlyComments.jack
# ./lexer Square.jack
# ./lexer SquareGame.jack

# Not Done

# ./lexer /test/IdentifiersOnly.jack
# ./lexer /test/NewLineInStr.jack
