SRC = parser.tab.c lex.yy.c ast.c symbol_table.c semantic.c tac.c metrics.c comparison.c main.c

codeclash: $(SRC)
	gcc -o codeclash $(SRC)

parser.tab.c parser.tab.h: parser.y
	bison -d -o parser.tab.c parser.y

lex.yy.c: lexer.l parser.tab.h
	flex -o lex.yy.c lexer.l

clean:
	rm -f codeclash codeclash.exe parser.tab.c parser.tab.h lex.yy.c
