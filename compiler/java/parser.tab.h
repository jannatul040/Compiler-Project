/* A Bison parser, made by GNU Bison 2.4.2.  */

/* Skeleton interface for Bison's Yacc-like parsers in C
   
      Copyright (C) 1984, 1989-1990, 2000-2006, 2009-2010 Free Software
   Foundation, Inc.
   
   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.
   
   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.
   
   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <http://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.
   
   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* "%code requires" blocks.  */

/* Line 1685 of yacc.c  */
#line 61 "parser.y"

    #include "../ast.h"



/* Line 1685 of yacc.c  */
#line 45 "parser.tab.h"

/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     INT = 258,
     FLOAT = 259,
     DOUBLE = 260,
     BOOL = 261,
     CHAR = 262,
     STRING = 263,
     VOID = 264,
     IF = 265,
     ELSE = 266,
     WHILE = 267,
     DO = 268,
     FOR = 269,
     TRUE = 270,
     FALSE = 271,
     BREAK = 272,
     CONTINUE = 273,
     RETURN = 274,
     CLASS = 275,
     PUBLIC = 276,
     PRIVATE = 277,
     PROTECTED = 278,
     STATIC = 279,
     NEW = 280,
     THIS = 281,
     SYSTEM = 282,
     OUT = 283,
     PRINTLN = 284,
     PRINT = 285,
     PLUS = 286,
     MINUS = 287,
     MULTIPLY = 288,
     DIVIDE = 289,
     MODULO = 290,
     EQ = 291,
     NE = 292,
     LE = 293,
     GE = 294,
     LT = 295,
     GT = 296,
     AND = 297,
     OR = 298,
     NOT = 299,
     ASSIGN = 300,
     INC = 301,
     DEC = 302,
     DOT = 303,
     SEMICOLON = 304,
     COMMA = 305,
     COLON = 306,
     LPAREN = 307,
     RPAREN = 308,
     LBRACE = 309,
     RBRACE = 310,
     LBRACKET = 311,
     RBRACKET = 312,
     NUMBER_TOKEN = 313,
     IDENTIFIER_TOKEN = 314,
     STRING_TOKEN = 315,
     CHAR_TOKEN = 316,
     LOWER_THAN_ELSE = 317
   };
#endif



#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
{

/* Line 1685 of yacc.c  */
#line 65 "parser.y"

    ASTNode *node;
    char *text;



/* Line 1685 of yacc.c  */
#line 131 "parser.tab.h"
} YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
#endif

extern YYSTYPE yylval;


