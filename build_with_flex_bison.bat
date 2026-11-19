
@echo off
REM Run this file whenever you make changes to parser.y or lexer.l (win_flex and win_bison are required)
win_bison -d -o parser.tab.c parser.y
win_flex -o lex.yy.c lexer.l
gcc -o codeclash.exe parser.tab.c lex.yy.c ast.c symbol_table.c semantic.c tac.c metrics.c comparison.c main.c
echo Build done: codeclash.exe
