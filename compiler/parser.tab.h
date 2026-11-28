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
     PRINT = 270,
     INPUT = 271,
     TRUE = 272,
     FALSE = 273,
     SWITCH = 274,
     CASE = 275,
     DEFAULT = 276,
     BREAK = 277,
     CONTINUE = 278,
     RETURN = 279,
     CLASS = 280,
     PUBLIC = 281,
     PRIVATE = 282,
     STATIC = 283,
     NEW = 284,
     THIS = 285,
     SUPER = 286,
     PLUS = 287,
     MINUS = 288,
     MULTIPLY = 289,
     DIVIDE = 290,
     MODULO = 291,
     EQ = 292,
     NE = 293,
     LE = 294,
     GE = 295,
     LT = 296,
     GT = 297,
     AND = 298,
     OR = 299,
     NOT = 300,
     ASSIGN = 301,
     INC = 302,
     DEC = 303,
     DOT = 304,
     SEMICOLON = 305,
     COMMA = 306,
     COLON = 307,
     LPAREN = 308,
     RPAREN = 309,
     LBRACE = 310,
     RBRACE = 311,
     LBRACKET = 312,
     RBRACKET = 313,
     NUMBER_TOKEN = 314,
     IDENTIFIER_TOKEN = 315,
     CHAR_TOKEN = 316,
     STRING_TOKEN = 317,
     LOWER_THAN_ELSE = 318,
     UMINUS = 319
   };
#endif



#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
{

/* Line 1685 of yacc.c  */
#line 61 "parser.y"

    ASTNode *node;
    char *text;



/* Line 1685 of yacc.c  */
#line 122 "parser.tab.h"
} YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
#endif

extern YYSTYPE yylval;


