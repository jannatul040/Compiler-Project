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
#line 64 "parser.y"

    #include "../ast.h"



/* Line 1685 of yacc.c  */
#line 45 "parser.tab.h"

/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     INCLUDE = 258,
     USING = 259,
     NAMESPACE = 260,
     STD = 261,
     COUT = 262,
     CIN = 263,
     ENDL = 264,
     OUTPUT_OP = 265,
     INPUT_OP = 266,
     INT = 267,
     FLOAT = 268,
     DOUBLE = 269,
     BOOL = 270,
     CHAR = 271,
     STRING = 272,
     VOID = 273,
     IF = 274,
     ELSE = 275,
     WHILE = 276,
     DO = 277,
     FOR = 278,
     PRINT = 279,
     INPUT = 280,
     TRUE = 281,
     FALSE = 282,
     BREAK = 283,
     CONTINUE = 284,
     RETURN = 285,
     CLASS = 286,
     PUBLIC = 287,
     PRIVATE = 288,
     PROTECTED = 289,
     STATIC = 290,
     NEW = 291,
     THIS = 292,
     PLUS = 293,
     MINUS = 294,
     MULTIPLY = 295,
     DIVIDE = 296,
     MODULO = 297,
     EQ = 298,
     NE = 299,
     LE = 300,
     GE = 301,
     LT = 302,
     GT = 303,
     AND = 304,
     OR = 305,
     NOT = 306,
     ASSIGN = 307,
     INC = 308,
     DEC = 309,
     DOT = 310,
     SEMICOLON = 311,
     COMMA = 312,
     COLON = 313,
     LPAREN = 314,
     RPAREN = 315,
     LBRACE = 316,
     RBRACE = 317,
     LBRACKET = 318,
     RBRACKET = 319,
     NUMBER_TOKEN = 320,
     IDENTIFIER_TOKEN = 321,
     STRING_TOKEN = 322,
     CHAR_TOKEN = 323,
     UMINUS = 324,
     LOWER_THAN_ELSE = 325
   };
#endif



#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
{

/* Line 1685 of yacc.c  */
#line 70 "parser.y"

    ASTNode *node;
    char *text;



/* Line 1685 of yacc.c  */
#line 139 "parser.tab.h"
} YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
#endif

extern YYSTYPE yylval;


