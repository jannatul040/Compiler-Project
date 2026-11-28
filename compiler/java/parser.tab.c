/* A Bison parser, made by GNU Bison 2.4.2.  */

/* Skeleton implementation for Bison's Yacc-like parsers in C
   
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

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output.  */
#define YYBISON 1

/* Bison version.  */
#define YYBISON_VERSION "2.4.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1

/* Using locations.  */
#define YYLSP_NEEDED 0



/* Copy the first part of user declarations.  */

/* Line 189 of yacc.c  */
#line 2 "parser.y"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../ast.h"

extern int lineNumber;

ASTNode *root = NULL;

int yylex(void);
void yyerror(const char *message);

static ASTNode *appendNode(ASTNode *list, ASTNode *node)
{
    if (node == NULL)
        return list;

    if (list == NULL)
        return node;

    ASTNode *current = list;

    while (current->next != NULL)
        current = current->next;

    current->next = node;
    return list;
}

static ASTNode *makeBinary(const char *op,
                           ASTNode *left,
                           ASTNode *right)
{
    ASTNode *node = createNode(NODE_BINARY, op, lineNumber);
    node->left = left;
    node->right = right;
    return node;
}

static ASTNode *makeAssignment(ASTNode *left, ASTNode *right)
{
    ASTNode *node = createNode(NODE_ASSIGNMENT, "=", lineNumber);
    node->left = left;
    node->right = right;
    return node;
}

static ASTNode *makeDeclaration(const char *type,
                                ASTNode *identifier,
                                ASTNode *initializer)
{
    ASTNode *node = createNode(NODE_DECLARATION, type, lineNumber);
    node->left = identifier;
    node->right = initializer;
    return node;
}


/* Line 189 of yacc.c  */
#line 132 "parser.tab.c"

/* Enabling traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif

/* Enabling verbose error messages.  */
#ifdef YYERROR_VERBOSE
# undef YYERROR_VERBOSE
# define YYERROR_VERBOSE 1
#else
# define YYERROR_VERBOSE 0
#endif

/* Enabling the token table.  */
#ifndef YYTOKEN_TABLE
# define YYTOKEN_TABLE 0
#endif

/* "%code requires" blocks.  */

/* Line 209 of yacc.c  */
#line 61 "parser.y"

    #include "../ast.h"



/* Line 209 of yacc.c  */
#line 162 "parser.tab.c"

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

/* Line 214 of yacc.c  */
#line 65 "parser.y"

    ASTNode *node;
    char *text;



/* Line 214 of yacc.c  */
#line 248 "parser.tab.c"
} YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
#endif


/* Copy the second part of user declarations.  */


/* Line 264 of yacc.c  */
#line 260 "parser.tab.c"

#ifdef short
# undef short
#endif

#ifdef YYTYPE_UINT8
typedef YYTYPE_UINT8 yytype_uint8;
#else
typedef unsigned char yytype_uint8;
#endif

#ifdef YYTYPE_INT8
typedef YYTYPE_INT8 yytype_int8;
#elif (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
typedef signed char yytype_int8;
#else
typedef short int yytype_int8;
#endif

#ifdef YYTYPE_UINT16
typedef YYTYPE_UINT16 yytype_uint16;
#else
typedef unsigned short int yytype_uint16;
#endif

#ifdef YYTYPE_INT16
typedef YYTYPE_INT16 yytype_int16;
#else
typedef short int yytype_int16;
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif ! defined YYSIZE_T && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned int
# endif
#endif

#define YYSIZE_MAXIMUM ((YYSIZE_T) -1)

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(msgid) dgettext ("bison-runtime", msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(msgid) msgid
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YYUSE(e) ((void) (e))
#else
# define YYUSE(e) /* empty */
#endif

/* Identity function, used to suppress warnings about constant conditions.  */
#ifndef lint
# define YYID(n) (n)
#else
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static int
YYID (int yyi)
#else
static int
YYID (yyi)
    int yyi;
#endif
{
  return yyi;
}
#endif

#if ! defined yyoverflow || YYERROR_VERBOSE

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#     ifndef _STDLIB_H
#      define _STDLIB_H 1
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's `empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (YYID (0))
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined _STDLIB_H \
       && ! ((defined YYMALLOC || defined malloc) \
	     && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef _STDLIB_H
#    define _STDLIB_H 1
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* ! defined yyoverflow || YYERROR_VERBOSE */


#if (! defined yyoverflow \
     && (! defined __cplusplus \
	 || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yytype_int16 yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (sizeof (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (sizeof (yytype_int16) + sizeof (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

/* Copy COUNT objects from FROM to TO.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(To, From, Count) \
      __builtin_memcpy (To, From, (Count) * sizeof (*(From)))
#  else
#   define YYCOPY(To, From, Count)		\
      do					\
	{					\
	  YYSIZE_T yyi;				\
	  for (yyi = 0; yyi < (Count); yyi++)	\
	    (To)[yyi] = (From)[yyi];		\
	}					\
      while (YYID (0))
#  endif
# endif

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)				\
    do									\
      {									\
	YYSIZE_T yynewbytes;						\
	YYCOPY (&yyptr->Stack_alloc, Stack, yysize);			\
	Stack = &yyptr->Stack_alloc;					\
	yynewbytes = yystacksize * sizeof (*Stack) + YYSTACK_GAP_MAXIMUM; \
	yyptr += yynewbytes / sizeof (*yyptr);				\
      }									\
    while (YYID (0))

#endif

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  12
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   253

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  63
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  39
/* YYNRULES -- Number of rules.  */
#define YYNRULES  108
/* YYNRULES -- Number of states.  */
#define YYNSTATES  206

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   317

#define YYTRANSLATE(YYX)						\
  ((unsigned int) (YYX) <= YYMAXUTOK ? yytranslate[YYX] : YYUNDEFTOK)

/* YYTRANSLATE[YYLEX] -- Bison symbol number corresponding to YYLEX.  */
static const yytype_uint8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const yytype_uint16 yyprhs[] =
{
       0,     0,     3,     5,     7,    10,    12,    15,    17,    19,
      21,    23,    25,    27,    29,    31,    33,    35,    37,    38,
      41,    48,    54,    55,    58,    62,    68,    75,    82,    90,
      91,    93,    95,    99,   103,   107,   108,   111,   113,   115,
     118,   120,   122,   124,   126,   128,   130,   134,   137,   140,
     143,   145,   149,   155,   162,   166,   169,   172,   182,   192,
     193,   195,   201,   209,   215,   223,   233,   234,   237,   242,
     244,   245,   247,   249,   251,   255,   257,   261,   263,   267,
     271,   273,   277,   281,   285,   289,   291,   295,   299,   301,
     305,   309,   313,   315,   318,   321,   323,   328,   333,   335,
     337,   339,   341,   343,   345,   349,   350,   352,   354
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int8 yyrhs[] =
{
      64,     0,    -1,    65,    -1,    70,    -1,    65,    70,    -1,
      67,    -1,    66,    67,    -1,    21,    -1,    22,    -1,    23,
      -1,    24,    -1,     3,    -1,     4,    -1,     5,    -1,     6,
      -1,     7,    -1,     8,    -1,     9,    -1,    -1,    56,    57,
      -1,    66,    20,    59,    54,    71,    55,    -1,    20,    59,
      54,    71,    55,    -1,    -1,    71,    72,    -1,    68,    59,
      49,    -1,    68,    59,    45,    90,    49,    -1,    68,    59,
      56,    58,    57,    49,    -1,    68,    59,    52,    73,    53,
      76,    -1,    66,    68,    59,    52,    73,    53,    76,    -1,
      -1,    74,    -1,    75,    -1,    74,    50,    75,    -1,    68,
      69,    59,    -1,    54,    77,    55,    -1,    -1,    77,    78,
      -1,    79,    -1,    80,    -1,    81,    49,    -1,    82,    -1,
      84,    -1,    85,    -1,    86,    -1,    87,    -1,    76,    -1,
      19,    90,    49,    -1,    19,    49,    -1,    17,    49,    -1,
      18,    49,    -1,    49,    -1,    68,    59,    49,    -1,    68,
      59,    45,    90,    49,    -1,    68,    59,    56,    58,    57,
      49,    -1,    59,    45,    90,    -1,    59,    46,    -1,    59,
      47,    -1,    27,    48,    28,    48,    29,    52,    83,    53,
      49,    -1,    27,    48,    28,    48,    30,    52,    83,    53,
      49,    -1,    -1,    90,    -1,    10,    52,    90,    53,    78,
      -1,    10,    52,    90,    53,    78,    11,    78,    -1,    12,
      52,    90,    53,    78,    -1,    13,    78,    12,    52,    90,
      53,    49,    -1,    14,    52,    88,    49,    83,    49,    89,
      53,    78,    -1,    -1,    68,    59,    -1,    68,    59,    45,
      90,    -1,    81,    -1,    -1,    81,    -1,    91,    -1,    92,
      -1,    91,    43,    92,    -1,    93,    -1,    92,    42,    93,
      -1,    94,    -1,    93,    36,    94,    -1,    93,    37,    94,
      -1,    95,    -1,    94,    40,    95,    -1,    94,    41,    95,
      -1,    94,    38,    95,    -1,    94,    39,    95,    -1,    96,
      -1,    95,    31,    96,    -1,    95,    32,    96,    -1,    97,
      -1,    96,    33,    97,    -1,    96,    34,    97,    -1,    96,
      35,    97,    -1,    98,    -1,    44,    97,    -1,    32,    97,
      -1,    99,    -1,    59,    56,    90,    57,    -1,    59,    52,
     100,    53,    -1,    58,    -1,    60,    -1,    61,    -1,    15,
      -1,    16,    -1,    59,    -1,    52,    90,    53,    -1,    -1,
     101,    -1,    90,    -1,   101,    50,    90,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,   117,   117,   126,   130,   139,   140,   144,   145,   146,
     147,   153,   154,   155,   156,   157,   158,   159,   164,   167,
     176,   183,   193,   196,   207,   216,   225,   237,   247,   261,
     264,   271,   275,   282,   301,   310,   313,   322,   323,   324,
     325,   326,   327,   328,   329,   330,   332,   338,   343,   348,
     353,   362,   370,   380,   395,   403,   417,   435,   442,   452,
     455,   464,   472,   485,   496,   507,   521,   525,   533,   541,
     546,   549,   558,   565,   569,   576,   580,   587,   591,   595,
     602,   606,   610,   614,   618,   625,   629,   633,   640,   644,
     648,   652,   659,   663,   668,   678,   683,   693,   703,   708,
     713,   718,   723,   728,   733,   743,   746,   753,   757
};
#endif

#if YYDEBUG || YYERROR_VERBOSE || YYTOKEN_TABLE
/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "INT", "FLOAT", "DOUBLE", "BOOL", "CHAR",
  "STRING", "VOID", "IF", "ELSE", "WHILE", "DO", "FOR", "TRUE", "FALSE",
  "BREAK", "CONTINUE", "RETURN", "CLASS", "PUBLIC", "PRIVATE", "PROTECTED",
  "STATIC", "NEW", "THIS", "SYSTEM", "OUT", "PRINTLN", "PRINT", "PLUS",
  "MINUS", "MULTIPLY", "DIVIDE", "MODULO", "EQ", "NE", "LE", "GE", "LT",
  "GT", "AND", "OR", "NOT", "ASSIGN", "INC", "DEC", "DOT", "SEMICOLON",
  "COMMA", "COLON", "LPAREN", "RPAREN", "LBRACE", "RBRACE", "LBRACKET",
  "RBRACKET", "NUMBER_TOKEN", "IDENTIFIER_TOKEN", "STRING_TOKEN",
  "CHAR_TOKEN", "LOWER_THAN_ELSE", "$accept", "program",
  "class_declarations", "modifier_list", "modifier", "type",
  "array_suffix", "class_declaration", "class_members", "class_member",
  "parameters", "parameter_list", "parameter", "block", "statements",
  "statement", "declaration", "array_declaration", "assignment",
  "print_statement", "optional_expression", "if_statement",
  "while_statement", "do_statement", "for_statement", "for_init",
  "for_update", "expression", "logical_or", "logical_and", "equality",
  "relational", "additive", "multiplicative", "unary", "postfix",
  "primary", "arguments", "argument_list", 0
};
#endif

# ifdef YYPRINT
/* YYTOKNUM[YYLEX-NUM] -- Internal token number corresponding to
   token YYLEX-NUM.  */
static const yytype_uint16 yytoknum[] =
{
       0,   256,   257,   258,   259,   260,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,   288,   289,   290,   291,   292,   293,   294,
     295,   296,   297,   298,   299,   300,   301,   302,   303,   304,
     305,   306,   307,   308,   309,   310,   311,   312,   313,   314,
     315,   316,   317
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint8 yyr1[] =
{
       0,    63,    64,    65,    65,    66,    66,    67,    67,    67,
      67,    68,    68,    68,    68,    68,    68,    68,    69,    69,
      70,    70,    71,    71,    72,    72,    72,    72,    72,    73,
      73,    74,    74,    75,    76,    77,    77,    78,    78,    78,
      78,    78,    78,    78,    78,    78,    78,    78,    78,    78,
      78,    79,    79,    80,    81,    81,    81,    82,    82,    83,
      83,    84,    84,    85,    86,    87,    88,    88,    88,    88,
      89,    89,    90,    91,    91,    92,    92,    93,    93,    93,
      94,    94,    94,    94,    94,    95,    95,    95,    96,    96,
      96,    96,    97,    97,    97,    98,    98,    98,    99,    99,
      99,    99,    99,    99,    99,   100,   100,   101,   101
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,     1,     1,     2,     1,     2,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     0,     2,
       6,     5,     0,     2,     3,     5,     6,     6,     7,     0,
       1,     1,     3,     3,     3,     0,     2,     1,     1,     2,
       1,     1,     1,     1,     1,     1,     3,     2,     2,     2,
       1,     3,     5,     6,     3,     2,     2,     9,     9,     0,
       1,     5,     7,     5,     7,     9,     0,     2,     4,     1,
       0,     1,     1,     1,     3,     1,     3,     1,     3,     3,
       1,     3,     3,     3,     3,     1,     3,     3,     1,     3,
       3,     3,     1,     2,     2,     1,     4,     4,     1,     1,
       1,     1,     1,     1,     3,     0,     1,     1,     3
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       0,     0,     7,     8,     9,    10,     0,     2,     0,     5,
       3,     0,     1,     4,     0,     6,    22,     0,     0,    22,
      11,    12,    13,    14,    15,    16,    17,    21,     0,     0,
      23,     0,     0,     0,    20,     0,     0,    24,    29,     0,
      29,   101,   102,     0,     0,     0,    98,   103,    99,   100,
       0,    72,    73,    75,    77,    80,    85,    88,    92,    95,
      18,     0,    30,    31,     0,     0,    94,    93,     0,   105,
       0,    25,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   104,   107,     0,   106,     0,    74,    76,    78,    79,
      83,    84,    81,    82,    86,    87,    89,    90,    91,    19,
      33,    35,    27,    32,    26,    28,    97,     0,    96,     0,
     108,     0,     0,     0,     0,     0,     0,     0,     0,    50,
      34,     0,     0,    45,    36,    37,    38,     0,    40,    41,
      42,    43,    44,     0,     0,     0,    66,    48,    49,    47,
       0,     0,     0,    55,    56,     0,    39,     0,     0,     0,
       0,    69,     0,    46,     0,    54,     0,    51,     0,     0,
       0,     0,    67,    59,     0,     0,     0,    61,    63,     0,
       0,     0,    60,     0,     0,    52,     0,     0,     0,    68,
      70,    59,    59,    53,    62,    64,    71,     0,     0,     0,
       0,     0,     0,    65,    57,    58
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,     6,     7,     8,     9,   132,    86,    10,    18,    30,
      61,    62,    63,   133,   119,   134,   135,   136,   137,   138,
     181,   139,   140,   141,   142,   162,   197,   182,    51,    52,
      53,    54,    55,    56,    57,    58,    59,    93,    94
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -137
static const yytype_int16 yypact[] =
{
     100,   -53,  -137,  -137,  -137,  -137,    20,   100,   116,  -137,
    -137,   -23,  -137,  -137,   -46,  -137,  -137,   -19,   149,  -137,
    -137,  -137,  -137,  -137,  -137,  -137,  -137,  -137,   184,   -15,
    -137,   156,    -6,    13,  -137,     7,   170,  -137,    69,     3,
      69,  -137,  -137,   170,   170,   170,  -137,   -49,  -137,  -137,
      54,    82,    28,    27,    45,    58,    93,  -137,  -137,  -137,
      78,    94,    95,  -137,    91,    96,  -137,  -137,    97,   170,
     170,  -137,   170,   170,   170,   170,   170,   170,   170,   170,
     170,   170,   170,   170,   170,   109,   108,   114,    69,   120,
     114,  -137,  -137,   121,   125,   119,    28,    27,    45,    45,
      58,    58,    58,    58,    93,    93,  -137,  -137,  -137,  -137,
    -137,  -137,  -137,  -137,  -137,  -137,  -137,   170,  -137,    33,
    -137,   131,   132,    92,   142,   146,   147,   166,   151,  -137,
    -137,    86,   138,  -137,  -137,  -137,  -137,   152,  -137,  -137,
    -137,  -137,  -137,   170,   170,   188,    21,  -137,  -137,  -137,
     154,   181,   170,  -137,  -137,   -41,  -137,   159,   160,   164,
     158,  -137,   171,  -137,   173,  -137,   170,  -137,   161,    92,
      92,   170,   178,   170,    38,   183,   176,   223,  -137,   182,
     170,   187,  -137,   185,   186,  -137,   190,    92,   191,  -137,
     189,   170,   170,  -137,  -137,  -137,  -137,   192,   193,   194,
      92,   195,   200,  -137,  -137,  -137
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -137,  -137,  -137,   -13,     4,   -17,  -137,   234,   224,  -137,
     202,  -137,   162,   -68,  -137,  -121,  -137,  -137,  -136,  -137,
     -98,  -137,  -137,  -137,  -137,  -137,  -137,   -36,  -137,   179,
     180,    43,    36,    62,   -27,  -137,  -137,  -137,  -137
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -1
static const yytype_uint8 yytable[] =
{
      50,    29,   145,    69,   166,    28,    11,    70,   167,    68,
     161,    32,    15,    17,    29,   168,    66,    67,    28,   112,
      12,    60,   115,    60,    20,    21,    22,    23,    24,    25,
      26,    16,    15,    92,    95,    19,    20,    21,    22,    23,
      24,    25,    26,   121,    33,   122,   123,   124,   177,   178,
     125,   126,   127,    35,   196,   106,   107,   108,    36,    40,
     128,    64,    37,    74,    75,    38,   194,   183,   184,    39,
      73,    60,    20,    21,    22,    23,    24,    25,    26,   203,
     131,   120,   129,    76,    77,    78,    79,   111,   130,    80,
      81,   150,   131,   198,   199,    20,    21,    22,    23,    24,
      25,    26,   121,    71,   122,   123,   124,   157,   158,   125,
     126,   127,   100,   101,   102,   103,   165,    98,    99,   128,
       1,     2,     3,     4,     5,    72,    82,    83,    84,   160,
     175,   152,   153,   154,    85,   179,    14,     2,     3,     4,
       5,   129,   104,   105,   189,    88,   111,    87,    89,    90,
      91,   131,    20,    21,    22,    23,    24,    25,    26,    20,
      21,    22,    23,    24,    25,    26,   109,   110,   111,   114,
       2,     3,     4,     5,   116,   117,   118,     2,     3,     4,
       5,    41,    42,   143,   144,    41,    42,    20,    21,    22,
      23,    24,    25,    26,   146,   147,   148,   155,    43,   151,
     159,   156,    43,   163,    27,     2,     3,     4,     5,   164,
      44,    34,   169,   170,    44,   149,   171,   172,    45,   176,
     173,   174,    45,   180,    46,    47,    48,    49,    46,    47,
      48,    49,   185,   186,   187,   188,   190,   191,   192,   193,
     195,    13,    65,    31,   204,   200,   201,   202,   131,   205,
     113,    96,     0,    97
};

static const yytype_int16 yycheck[] =
{
      36,    18,   123,    52,    45,    18,    59,    56,    49,    45,
     146,    28,     8,    59,    31,    56,    43,    44,    31,    87,
       0,    38,    90,    40,     3,     4,     5,     6,     7,     8,
       9,    54,    28,    69,    70,    54,     3,     4,     5,     6,
       7,     8,     9,    10,    59,    12,    13,    14,   169,   170,
      17,    18,    19,    59,   190,    82,    83,    84,    45,    52,
      27,    58,    49,    36,    37,    52,   187,    29,    30,    56,
      42,    88,     3,     4,     5,     6,     7,     8,     9,   200,
      59,   117,    49,    38,    39,    40,    41,    54,    55,    31,
      32,   127,    59,   191,   192,     3,     4,     5,     6,     7,
       8,     9,    10,    49,    12,    13,    14,   143,   144,    17,
      18,    19,    76,    77,    78,    79,   152,    74,    75,    27,
      20,    21,    22,    23,    24,    43,    33,    34,    35,   146,
     166,    45,    46,    47,    56,   171,    20,    21,    22,    23,
      24,    49,    80,    81,   180,    50,    54,    53,    57,    53,
      53,    59,     3,     4,     5,     6,     7,     8,     9,     3,
       4,     5,     6,     7,     8,     9,    57,    59,    54,    49,
      21,    22,    23,    24,    53,    50,    57,    21,    22,    23,
      24,    15,    16,    52,    52,    15,    16,     3,     4,     5,
       6,     7,     8,     9,    52,    49,    49,    59,    32,    48,
      12,    49,    32,    49,    55,    21,    22,    23,    24,    28,
      44,    55,    53,    53,    44,    49,    52,    59,    52,    58,
      49,    48,    52,    45,    58,    59,    60,    61,    58,    59,
      60,    61,    49,    57,    11,    53,    49,    52,    52,    49,
      49,     7,    40,    19,    49,    53,    53,    53,    59,    49,
      88,    72,    -1,    73
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,    20,    21,    22,    23,    24,    64,    65,    66,    67,
      70,    59,     0,    70,    20,    67,    54,    59,    71,    54,
       3,     4,     5,     6,     7,     8,     9,    55,    66,    68,
      72,    71,    68,    59,    55,    59,    45,    49,    52,    56,
      52,    15,    16,    32,    44,    52,    58,    59,    60,    61,
      90,    91,    92,    93,    94,    95,    96,    97,    98,    99,
      68,    73,    74,    75,    58,    73,    97,    97,    90,    52,
      56,    49,    43,    42,    36,    37,    38,    39,    40,    41,
      31,    32,    33,    34,    35,    56,    69,    53,    50,    57,
      53,    53,    90,   100,   101,    90,    92,    93,    94,    94,
      95,    95,    95,    95,    96,    96,    97,    97,    97,    57,
      59,    54,    76,    75,    49,    76,    53,    50,    57,    77,
      90,    10,    12,    13,    14,    17,    18,    19,    27,    49,
      55,    59,    68,    76,    78,    79,    80,    81,    82,    84,
      85,    86,    87,    52,    52,    78,    52,    49,    49,    49,
      90,    48,    45,    46,    47,    59,    49,    90,    90,    12,
      68,    81,    88,    49,    28,    90,    45,    49,    56,    53,
      53,    52,    59,    49,    48,    90,    58,    78,    78,    90,
      45,    83,    90,    29,    30,    49,    57,    11,    53,    90,
      49,    52,    52,    49,    78,    49,    81,    89,    83,    83,
      53,    53,    53,    78,    49,    49
};

#define yyerrok		(yyerrstatus = 0)
#define yyclearin	(yychar = YYEMPTY)
#define YYEMPTY		(-2)
#define YYEOF		0

#define YYACCEPT	goto yyacceptlab
#define YYABORT		goto yyabortlab
#define YYERROR		goto yyerrorlab


/* Like YYERROR except do call yyerror.  This remains here temporarily
   to ease the transition to the new meaning of YYERROR, for GCC.
   Once GCC version 2 has supplanted version 1, this can go.  However,
   YYFAIL appears to be in use.  Nevertheless, it is formally deprecated
   in Bison 2.4.2's NEWS entry, where a plan to phase it out is
   discussed.  */

#define YYFAIL		goto yyerrlab
#if defined YYFAIL
  /* This is here to suppress warnings from the GCC cpp's
     -Wunused-macros.  Normally we don't worry about that warning, but
     some users do, and we want to make it easy for users to remove
     YYFAIL uses, which will produce warnings from Bison 2.5.  */
#endif

#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)					\
do								\
  if (yychar == YYEMPTY && yylen == 1)				\
    {								\
      yychar = (Token);						\
      yylval = (Value);						\
      yytoken = YYTRANSLATE (yychar);				\
      YYPOPSTACK (1);						\
      goto yybackup;						\
    }								\
  else								\
    {								\
      yyerror (YY_("syntax error: cannot back up")); \
      YYERROR;							\
    }								\
while (YYID (0))


#define YYTERROR	1
#define YYERRCODE	256


/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#define YYRHSLOC(Rhs, K) ((Rhs)[K])
#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)				\
    do									\
      if (YYID (N))                                                    \
	{								\
	  (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;	\
	  (Current).first_column = YYRHSLOC (Rhs, 1).first_column;	\
	  (Current).last_line    = YYRHSLOC (Rhs, N).last_line;		\
	  (Current).last_column  = YYRHSLOC (Rhs, N).last_column;	\
	}								\
      else								\
	{								\
	  (Current).first_line   = (Current).last_line   =		\
	    YYRHSLOC (Rhs, 0).last_line;				\
	  (Current).first_column = (Current).last_column =		\
	    YYRHSLOC (Rhs, 0).last_column;				\
	}								\
    while (YYID (0))
#endif


/* YY_LOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

#ifndef YY_LOCATION_PRINT
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
#  define YY_LOCATION_PRINT(File, Loc)			\
     fprintf (File, "%d.%d-%d.%d",			\
	      (Loc).first_line, (Loc).first_column,	\
	      (Loc).last_line,  (Loc).last_column)
# else
#  define YY_LOCATION_PRINT(File, Loc) ((void) 0)
# endif
#endif


/* YYLEX -- calling `yylex' with the right arguments.  */

#ifdef YYLEX_PARAM
# define YYLEX yylex (YYLEX_PARAM)
#else
# define YYLEX yylex ()
#endif

/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)			\
do {						\
  if (yydebug)					\
    YYFPRINTF Args;				\
} while (YYID (0))

# define YY_SYMBOL_PRINT(Title, Type, Value, Location)			  \
do {									  \
  if (yydebug)								  \
    {									  \
      YYFPRINTF (stderr, "%s ", Title);					  \
      yy_symbol_print (stderr,						  \
		  Type, Value); \
      YYFPRINTF (stderr, "\n");						  \
    }									  \
} while (YYID (0))


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_value_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_value_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (!yyvaluep)
    return;
# ifdef YYPRINT
  if (yytype < YYNTOKENS)
    YYPRINT (yyoutput, yytoknum[yytype], *yyvaluep);
# else
  YYUSE (yyoutput);
# endif
  switch (yytype)
    {
      default:
	break;
    }
}


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (yytype < YYNTOKENS)
    YYFPRINTF (yyoutput, "token %s (", yytname[yytype]);
  else
    YYFPRINTF (yyoutput, "nterm %s (", yytname[yytype]);

  yy_symbol_value_print (yyoutput, yytype, yyvaluep);
  YYFPRINTF (yyoutput, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_stack_print (yytype_int16 *yybottom, yytype_int16 *yytop)
#else
static void
yy_stack_print (yybottom, yytop)
    yytype_int16 *yybottom;
    yytype_int16 *yytop;
#endif
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)				\
do {								\
  if (yydebug)							\
    yy_stack_print ((Bottom), (Top));				\
} while (YYID (0))


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_reduce_print (YYSTYPE *yyvsp, int yyrule)
#else
static void
yy_reduce_print (yyvsp, yyrule)
    YYSTYPE *yyvsp;
    int yyrule;
#endif
{
  int yynrhs = yyr2[yyrule];
  int yyi;
  unsigned long int yylno = yyrline[yyrule];
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %lu):\n",
	     yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr, yyrhs[yyprhs[yyrule] + yyi],
		       &(yyvsp[(yyi + 1) - (yynrhs)])
		       		       );
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)		\
do {					\
  if (yydebug)				\
    yy_reduce_print (yyvsp, Rule); \
} while (YYID (0))

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args)
# define YY_SYMBOL_PRINT(Title, Type, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef	YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif



#if YYERROR_VERBOSE

# ifndef yystrlen
#  if defined __GLIBC__ && defined _STRING_H
#   define yystrlen strlen
#  else
/* Return the length of YYSTR.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static YYSIZE_T
yystrlen (const char *yystr)
#else
static YYSIZE_T
yystrlen (yystr)
    const char *yystr;
#endif
{
  YYSIZE_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
#  endif
# endif

# ifndef yystpcpy
#  if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#   define yystpcpy stpcpy
#  else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static char *
yystpcpy (char *yydest, const char *yysrc)
#else
static char *
yystpcpy (yydest, yysrc)
    char *yydest;
    const char *yysrc;
#endif
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
#  endif
# endif

# ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYSIZE_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYSIZE_T yyn = 0;
      char const *yyp = yystr;

      for (;;)
	switch (*++yyp)
	  {
	  case '\'':
	  case ',':
	    goto do_not_strip_quotes;

	  case '\\':
	    if (*++yyp != '\\')
	      goto do_not_strip_quotes;
	    /* Fall through.  */
	  default:
	    if (yyres)
	      yyres[yyn] = *yyp;
	    yyn++;
	    break;

	  case '"':
	    if (yyres)
	      yyres[yyn] = '\0';
	    return yyn;
	  }
    do_not_strip_quotes: ;
    }

  if (! yyres)
    return yystrlen (yystr);

  return yystpcpy (yyres, yystr) - yyres;
}
# endif

/* Copy into YYRESULT an error message about the unexpected token
   YYCHAR while in state YYSTATE.  Return the number of bytes copied,
   including the terminating null byte.  If YYRESULT is null, do not
   copy anything; just return the number of bytes that would be
   copied.  As a special case, return 0 if an ordinary "syntax error"
   message will do.  Return YYSIZE_MAXIMUM if overflow occurs during
   size calculation.  */
static YYSIZE_T
yysyntax_error (char *yyresult, int yystate, int yychar)
{
  int yyn = yypact[yystate];

  if (! (YYPACT_NINF < yyn && yyn <= YYLAST))
    return 0;
  else
    {
      int yytype = YYTRANSLATE (yychar);
      YYSIZE_T yysize0 = yytnamerr (0, yytname[yytype]);
      YYSIZE_T yysize = yysize0;
      YYSIZE_T yysize1;
      int yysize_overflow = 0;
      enum { YYERROR_VERBOSE_ARGS_MAXIMUM = 5 };
      char const *yyarg[YYERROR_VERBOSE_ARGS_MAXIMUM];
      int yyx;

# if 0
      /* This is so xgettext sees the translatable formats that are
	 constructed on the fly.  */
      YY_("syntax error, unexpected %s");
      YY_("syntax error, unexpected %s, expecting %s");
      YY_("syntax error, unexpected %s, expecting %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s");
# endif
      char *yyfmt;
      char const *yyf;
      static char const yyunexpected[] = "syntax error, unexpected %s";
      static char const yyexpecting[] = ", expecting %s";
      static char const yyor[] = " or %s";
      char yyformat[sizeof yyunexpected
		    + sizeof yyexpecting - 1
		    + ((YYERROR_VERBOSE_ARGS_MAXIMUM - 2)
		       * (sizeof yyor - 1))];
      char const *yyprefix = yyexpecting;

      /* Start YYX at -YYN if negative to avoid negative indexes in
	 YYCHECK.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;

      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yycount = 1;

      yyarg[0] = yytname[yytype];
      yyfmt = yystpcpy (yyformat, yyunexpected);

      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
	if (yycheck[yyx + yyn] == yyx && yyx != YYTERROR)
	  {
	    if (yycount == YYERROR_VERBOSE_ARGS_MAXIMUM)
	      {
		yycount = 1;
		yysize = yysize0;
		yyformat[sizeof yyunexpected - 1] = '\0';
		break;
	      }
	    yyarg[yycount++] = yytname[yyx];
	    yysize1 = yysize + yytnamerr (0, yytname[yyx]);
	    yysize_overflow |= (yysize1 < yysize);
	    yysize = yysize1;
	    yyfmt = yystpcpy (yyfmt, yyprefix);
	    yyprefix = yyor;
	  }

      yyf = YY_(yyformat);
      yysize1 = yysize + yystrlen (yyf);
      yysize_overflow |= (yysize1 < yysize);
      yysize = yysize1;

      if (yysize_overflow)
	return YYSIZE_MAXIMUM;

      if (yyresult)
	{
	  /* Avoid sprintf, as that infringes on the user's name space.
	     Don't have undefined behavior even if the translation
	     produced a string with the wrong number of "%s"s.  */
	  char *yyp = yyresult;
	  int yyi = 0;
	  while ((*yyp = *yyf) != '\0')
	    {
	      if (*yyp == '%' && yyf[1] == 's' && yyi < yycount)
		{
		  yyp += yytnamerr (yyp, yyarg[yyi++]);
		  yyf += 2;
		}
	      else
		{
		  yyp++;
		  yyf++;
		}
	    }
	}
      return yysize;
    }
}
#endif /* YYERROR_VERBOSE */


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yydestruct (const char *yymsg, int yytype, YYSTYPE *yyvaluep)
#else
static void
yydestruct (yymsg, yytype, yyvaluep)
    const char *yymsg;
    int yytype;
    YYSTYPE *yyvaluep;
#endif
{
  YYUSE (yyvaluep);

  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yytype, yyvaluep, yylocationp);

  switch (yytype)
    {

      default:
	break;
    }
}

/* Prevent warnings from -Wmissing-prototypes.  */
#ifdef YYPARSE_PARAM
#if defined __STDC__ || defined __cplusplus
int yyparse (void *YYPARSE_PARAM);
#else
int yyparse ();
#endif
#else /* ! YYPARSE_PARAM */
#if defined __STDC__ || defined __cplusplus
int yyparse (void);
#else
int yyparse ();
#endif
#endif /* ! YYPARSE_PARAM */


/* The lookahead symbol.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;

/* Number of syntax errors so far.  */
int yynerrs;



/*-------------------------.
| yyparse or yypush_parse.  |
`-------------------------*/

#ifdef YYPARSE_PARAM
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void *YYPARSE_PARAM)
#else
int
yyparse (YYPARSE_PARAM)
    void *YYPARSE_PARAM;
#endif
#else /* ! YYPARSE_PARAM */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void)
#else
int
yyparse ()

#endif
#endif
{


    int yystate;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus;

    /* The stacks and their tools:
       `yyss': related to states.
       `yyvs': related to semantic values.

       Refer to the stacks thru separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* The state stack.  */
    yytype_int16 yyssa[YYINITDEPTH];
    yytype_int16 *yyss;
    yytype_int16 *yyssp;

    /* The semantic value stack.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs;
    YYSTYPE *yyvsp;

    YYSIZE_T yystacksize;

  int yyn;
  int yyresult;
  /* Lookahead token as an internal (translated) token number.  */
  int yytoken;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;

#if YYERROR_VERBOSE
  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYSIZE_T yymsg_alloc = sizeof yymsgbuf;
#endif

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  yytoken = 0;
  yyss = yyssa;
  yyvs = yyvsa;
  yystacksize = YYINITDEPTH;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yystate = 0;
  yyerrstatus = 0;
  yynerrs = 0;
  yychar = YYEMPTY; /* Cause a token to be read.  */

  /* Initialize stack pointers.
     Waste one element of value and location stack
     so that they stay on the same level as the state stack.
     The wasted elements are never initialized.  */
  yyssp = yyss;
  yyvsp = yyvs;

  goto yysetstate;

/*------------------------------------------------------------.
| yynewstate -- Push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
 yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;

 yysetstate:
  *yyssp = yystate;

  if (yyss + yystacksize - 1 <= yyssp)
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYSIZE_T yysize = yyssp - yyss + 1;

#ifdef yyoverflow
      {
	/* Give user a chance to reallocate the stack.  Use copies of
	   these so that the &'s don't force the real ones into
	   memory.  */
	YYSTYPE *yyvs1 = yyvs;
	yytype_int16 *yyss1 = yyss;

	/* Each stack pointer address is followed by the size of the
	   data in use in that stack, in bytes.  This used to be a
	   conditional around just the two extra args, but that might
	   be undefined if yyoverflow is a macro.  */
	yyoverflow (YY_("memory exhausted"),
		    &yyss1, yysize * sizeof (*yyssp),
		    &yyvs1, yysize * sizeof (*yyvsp),
		    &yystacksize);

	yyss = yyss1;
	yyvs = yyvs1;
      }
#else /* no yyoverflow */
# ifndef YYSTACK_RELOCATE
      goto yyexhaustedlab;
# else
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
	goto yyexhaustedlab;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
	yystacksize = YYMAXDEPTH;

      {
	yytype_int16 *yyss1 = yyss;
	union yyalloc *yyptr =
	  (union yyalloc *) YYSTACK_ALLOC (YYSTACK_BYTES (yystacksize));
	if (! yyptr)
	  goto yyexhaustedlab;
	YYSTACK_RELOCATE (yyss_alloc, yyss);
	YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
	if (yyss1 != yyssa)
	  YYSTACK_FREE (yyss1);
      }
# endif
#endif /* no yyoverflow */

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YYDPRINTF ((stderr, "Stack size increased to %lu\n",
		  (unsigned long int) yystacksize));

      if (yyss + yystacksize - 1 <= yyssp)
	YYABORT;
    }

  YYDPRINTF ((stderr, "Entering state %d\n", yystate));

  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;

/*-----------.
| yybackup.  |
`-----------*/
yybackup:

  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yyn == YYPACT_NINF)
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either YYEMPTY or YYEOF or a valid lookahead symbol.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token: "));
      yychar = YYLEX;
    }

  if (yychar <= YYEOF)
    {
      yychar = yytoken = YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yyn == 0 || yyn == YYTABLE_NINF)
	goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);

  /* Discard the shifted token.  */
  yychar = YYEMPTY;

  yystate = yyn;
  *++yyvsp = yylval;

  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- Do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     `$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
        case 2:

/* Line 1464 of yacc.c  */
#line 118 "parser.y"
    {
        root = createNode(NODE_PROGRAM, "Java Program", lineNumber);
        root->body = (yyvsp[(1) - (1)].node);
        (yyval.node) = root;
    ;}
    break;

  case 3:

/* Line 1464 of yacc.c  */
#line 127 "parser.y"
    {
        (yyval.node) = (yyvsp[(1) - (1)].node);
    ;}
    break;

  case 4:

/* Line 1464 of yacc.c  */
#line 131 "parser.y"
    {
        (yyval.node) = appendNode((yyvsp[(1) - (2)].node), (yyvsp[(2) - (2)].node));
    ;}
    break;

  case 11:

/* Line 1464 of yacc.c  */
#line 153 "parser.y"
    { (yyval.text) = "int"; ;}
    break;

  case 12:

/* Line 1464 of yacc.c  */
#line 154 "parser.y"
    { (yyval.text) = "float"; ;}
    break;

  case 13:

/* Line 1464 of yacc.c  */
#line 155 "parser.y"
    { (yyval.text) = "double"; ;}
    break;

  case 14:

/* Line 1464 of yacc.c  */
#line 156 "parser.y"
    { (yyval.text) = "bool"; ;}
    break;

  case 15:

/* Line 1464 of yacc.c  */
#line 157 "parser.y"
    { (yyval.text) = "char"; ;}
    break;

  case 16:

/* Line 1464 of yacc.c  */
#line 158 "parser.y"
    { (yyval.text) = "string"; ;}
    break;

  case 17:

/* Line 1464 of yacc.c  */
#line 159 "parser.y"
    { (yyval.text) = "void"; ;}
    break;

  case 18:

/* Line 1464 of yacc.c  */
#line 164 "parser.y"
    {
          (yyval.text) = "";
      ;}
    break;

  case 19:

/* Line 1464 of yacc.c  */
#line 168 "parser.y"
    {
          (yyval.text) = "[]";
      ;}
    break;

  case 20:

/* Line 1464 of yacc.c  */
#line 178 "parser.y"
    {
        (yyval.node) = createNode(NODE_CLASS, (yyvsp[(3) - (6)].text), lineNumber);
        (yyval.node)->body = (yyvsp[(5) - (6)].node);
    ;}
    break;

  case 21:

/* Line 1464 of yacc.c  */
#line 185 "parser.y"
    {
        (yyval.node) = createNode(NODE_CLASS, (yyvsp[(2) - (5)].text), lineNumber);
        (yyval.node)->body = (yyvsp[(4) - (5)].node);
    ;}
    break;

  case 22:

/* Line 1464 of yacc.c  */
#line 193 "parser.y"
    {
          (yyval.node) = NULL;
      ;}
    break;

  case 23:

/* Line 1464 of yacc.c  */
#line 197 "parser.y"
    {
          (yyval.node) = appendNode((yyvsp[(1) - (2)].node), (yyvsp[(2) - (2)].node));
      ;}
    break;

  case 24:

/* Line 1464 of yacc.c  */
#line 208 "parser.y"
    {
        ASTNode *id =
            createNode(NODE_IDENTIFIER, (yyvsp[(2) - (3)].text), lineNumber);

        (yyval.node) = makeDeclaration((yyvsp[(1) - (3)].text), id, NULL);
    ;}
    break;

  case 25:

/* Line 1464 of yacc.c  */
#line 217 "parser.y"
    {
        ASTNode *id =
            createNode(NODE_IDENTIFIER, (yyvsp[(2) - (5)].text), lineNumber);

        (yyval.node) = makeDeclaration((yyvsp[(1) - (5)].text), id, (yyvsp[(4) - (5)].node));
    ;}
    break;

  case 26:

/* Line 1464 of yacc.c  */
#line 227 "parser.y"
    {
        ASTNode *id =
            createNode(NODE_IDENTIFIER, (yyvsp[(2) - (6)].text), lineNumber);

        (yyval.node) = makeDeclaration((yyvsp[(1) - (6)].text), id, NULL);
        (yyval.node)->isArray = 1;
        (yyval.node)->arraySize = atoi((yyvsp[(4) - (6)].text));
    ;}
    break;

  case 27:

/* Line 1464 of yacc.c  */
#line 239 "parser.y"
    {
        (yyval.node) = createNode(NODE_FUNCTION, (yyvsp[(2) - (6)].text), lineNumber);
        strcpy((yyval.node)->dataType, (yyvsp[(1) - (6)].text));
        (yyval.node)->parameters = (yyvsp[(4) - (6)].node);
        (yyval.node)->body = (yyvsp[(6) - (6)].node);
    ;}
    break;

  case 28:

/* Line 1464 of yacc.c  */
#line 249 "parser.y"
    {
        (yyval.node) = createNode(NODE_FUNCTION, (yyvsp[(3) - (7)].text), lineNumber);
        strcpy((yyval.node)->dataType, (yyvsp[(2) - (7)].text));
        (yyval.node)->parameters = (yyvsp[(5) - (7)].node);
        (yyval.node)->body = (yyvsp[(7) - (7)].node);
    ;}
    break;

  case 29:

/* Line 1464 of yacc.c  */
#line 261 "parser.y"
    {
          (yyval.node) = NULL;
      ;}
    break;

  case 30:

/* Line 1464 of yacc.c  */
#line 265 "parser.y"
    {
          (yyval.node) = (yyvsp[(1) - (1)].node);
      ;}
    break;

  case 31:

/* Line 1464 of yacc.c  */
#line 272 "parser.y"
    {
        (yyval.node) = (yyvsp[(1) - (1)].node);
    ;}
    break;

  case 32:

/* Line 1464 of yacc.c  */
#line 276 "parser.y"
    {
        (yyval.node) = appendNode((yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 33:

/* Line 1464 of yacc.c  */
#line 283 "parser.y"
    {
        (yyval.node) = createNode(NODE_PARAMETER, (yyvsp[(1) - (3)].text), lineNumber);

        if (strcmp((yyvsp[(2) - (3)].text), "[]") == 0) {
            (yyval.node)->isArray = 1;

            snprintf((yyval.node)->value, sizeof((yyval.node)->value),
                     "%s[]", (yyvsp[(1) - (3)].text));
        }

        (yyval.node)->left =
            createNode(NODE_IDENTIFIER, (yyvsp[(3) - (3)].text), lineNumber);
    ;}
    break;

  case 34:

/* Line 1464 of yacc.c  */
#line 302 "parser.y"
    {
        (yyval.node) = createNode(NODE_BLOCK, "Block", lineNumber);
        (yyval.node)->body = (yyvsp[(2) - (3)].node);
    ;}
    break;

  case 35:

/* Line 1464 of yacc.c  */
#line 310 "parser.y"
    {
          (yyval.node) = NULL;
      ;}
    break;

  case 36:

/* Line 1464 of yacc.c  */
#line 314 "parser.y"
    {
          (yyval.node) = appendNode((yyvsp[(1) - (2)].node), (yyvsp[(2) - (2)].node));
      ;}
    break;

  case 46:

/* Line 1464 of yacc.c  */
#line 333 "parser.y"
    {
          (yyval.node) = createNode(NODE_RETURN, "return", lineNumber);
          (yyval.node)->left = (yyvsp[(2) - (3)].node);
      ;}
    break;

  case 47:

/* Line 1464 of yacc.c  */
#line 339 "parser.y"
    {
          (yyval.node) = createNode(NODE_RETURN, "return", lineNumber);
      ;}
    break;

  case 48:

/* Line 1464 of yacc.c  */
#line 344 "parser.y"
    {
          (yyval.node) = createNode(NODE_BREAK, "break", lineNumber);
      ;}
    break;

  case 49:

/* Line 1464 of yacc.c  */
#line 349 "parser.y"
    {
          (yyval.node) = createNode(NODE_CONTINUE, "continue", lineNumber);
      ;}
    break;

  case 50:

/* Line 1464 of yacc.c  */
#line 354 "parser.y"
    {
          (yyval.node) = createNode(NODE_EMPTY, "", lineNumber);
      ;}
    break;

  case 51:

/* Line 1464 of yacc.c  */
#line 363 "parser.y"
    {
        ASTNode *id =
            createNode(NODE_IDENTIFIER, (yyvsp[(2) - (3)].text), lineNumber);

        (yyval.node) = makeDeclaration((yyvsp[(1) - (3)].text), id, NULL);
    ;}
    break;

  case 52:

/* Line 1464 of yacc.c  */
#line 371 "parser.y"
    {
        ASTNode *id =
            createNode(NODE_IDENTIFIER, (yyvsp[(2) - (5)].text), lineNumber);

        (yyval.node) = makeDeclaration((yyvsp[(1) - (5)].text), id, (yyvsp[(4) - (5)].node));
    ;}
    break;

  case 53:

/* Line 1464 of yacc.c  */
#line 382 "parser.y"
    {
        ASTNode *id =
            createNode(NODE_IDENTIFIER, (yyvsp[(2) - (6)].text), lineNumber);

        (yyval.node) = makeDeclaration((yyvsp[(1) - (6)].text), id, NULL);
        (yyval.node)->isArray = 1;
        (yyval.node)->arraySize = atoi((yyvsp[(4) - (6)].text));
    ;}
    break;

  case 54:

/* Line 1464 of yacc.c  */
#line 396 "parser.y"
    {
        ASTNode *id =
            createNode(NODE_IDENTIFIER, (yyvsp[(1) - (3)].text), lineNumber);

        (yyval.node) = makeAssignment(id, (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 55:

/* Line 1464 of yacc.c  */
#line 404 "parser.y"
    {
        ASTNode *id1 =
            createNode(NODE_IDENTIFIER, (yyvsp[(1) - (2)].text), lineNumber);

        ASTNode *id2 =
            createNode(NODE_IDENTIFIER, (yyvsp[(1) - (2)].text), lineNumber);

        ASTNode *one =
            createNode(NODE_NUMBER, "1", lineNumber);

        (yyval.node) = makeAssignment(id1, makeBinary("+", id2, one));
    ;}
    break;

  case 56:

/* Line 1464 of yacc.c  */
#line 418 "parser.y"
    {
        ASTNode *id1 =
            createNode(NODE_IDENTIFIER, (yyvsp[(1) - (2)].text), lineNumber);

        ASTNode *id2 =
            createNode(NODE_IDENTIFIER, (yyvsp[(1) - (2)].text), lineNumber);

        ASTNode *one =
            createNode(NODE_NUMBER, "1", lineNumber);

        (yyval.node) = makeAssignment(id1, makeBinary("-", id2, one));
    ;}
    break;

  case 57:

/* Line 1464 of yacc.c  */
#line 437 "parser.y"
    {
        (yyval.node) = createNode(NODE_PRINT, "println", lineNumber);
        (yyval.node)->left = (yyvsp[(7) - (9)].node);
    ;}
    break;

  case 58:

/* Line 1464 of yacc.c  */
#line 444 "parser.y"
    {
        (yyval.node) = createNode(NODE_PRINT, "print", lineNumber);
        (yyval.node)->left = (yyvsp[(7) - (9)].node);
    ;}
    break;

  case 59:

/* Line 1464 of yacc.c  */
#line 452 "parser.y"
    {
          (yyval.node) = NULL;
      ;}
    break;

  case 60:

/* Line 1464 of yacc.c  */
#line 456 "parser.y"
    {
          (yyval.node) = (yyvsp[(1) - (1)].node);
      ;}
    break;

  case 61:

/* Line 1464 of yacc.c  */
#line 466 "parser.y"
    {
        (yyval.node) = createNode(NODE_IF, "if", lineNumber);
        (yyval.node)->condition = (yyvsp[(3) - (5)].node);
        (yyval.node)->body = (yyvsp[(5) - (5)].node);
    ;}
    break;

  case 62:

/* Line 1464 of yacc.c  */
#line 474 "parser.y"
    {
        (yyval.node) = createNode(NODE_IF, "if-else", lineNumber);
        (yyval.node)->condition = (yyvsp[(3) - (7)].node);
        (yyval.node)->body = (yyvsp[(5) - (7)].node);
        (yyval.node)->elseBody = (yyvsp[(7) - (7)].node);
    ;}
    break;

  case 63:

/* Line 1464 of yacc.c  */
#line 486 "parser.y"
    {
        (yyval.node) = createNode(NODE_WHILE, "while", lineNumber);
        (yyval.node)->condition = (yyvsp[(3) - (5)].node);
        (yyval.node)->body = (yyvsp[(5) - (5)].node);
    ;}
    break;

  case 64:

/* Line 1464 of yacc.c  */
#line 497 "parser.y"
    {
        (yyval.node) = createNode(NODE_DO_WHILE, "do-while", lineNumber);
        (yyval.node)->body = (yyvsp[(2) - (7)].node);
        (yyval.node)->condition = (yyvsp[(5) - (7)].node);
    ;}
    break;

  case 65:

/* Line 1464 of yacc.c  */
#line 510 "parser.y"
    {
        (yyval.node) = createNode(NODE_FOR, "for", lineNumber);
        (yyval.node)->init = (yyvsp[(3) - (9)].node);
        (yyval.node)->condition = (yyvsp[(5) - (9)].node);
        (yyval.node)->update = (yyvsp[(7) - (9)].node);
        (yyval.node)->body = (yyvsp[(9) - (9)].node);
    ;}
    break;

  case 66:

/* Line 1464 of yacc.c  */
#line 521 "parser.y"
    {
          (yyval.node) = NULL;
      ;}
    break;

  case 67:

/* Line 1464 of yacc.c  */
#line 526 "parser.y"
    {
          ASTNode *id =
              createNode(NODE_IDENTIFIER, (yyvsp[(2) - (2)].text), lineNumber);

          (yyval.node) = makeDeclaration((yyvsp[(1) - (2)].text), id, NULL);
      ;}
    break;

  case 68:

/* Line 1464 of yacc.c  */
#line 534 "parser.y"
    {
          ASTNode *id =
              createNode(NODE_IDENTIFIER, (yyvsp[(2) - (4)].text), lineNumber);

          (yyval.node) = makeDeclaration((yyvsp[(1) - (4)].text), id, (yyvsp[(4) - (4)].node));
      ;}
    break;

  case 70:

/* Line 1464 of yacc.c  */
#line 546 "parser.y"
    {
          (yyval.node) = NULL;
      ;}
    break;

  case 71:

/* Line 1464 of yacc.c  */
#line 550 "parser.y"
    {
          (yyval.node) = (yyvsp[(1) - (1)].node);
      ;}
    break;

  case 72:

/* Line 1464 of yacc.c  */
#line 559 "parser.y"
    {
        (yyval.node) = (yyvsp[(1) - (1)].node);
    ;}
    break;

  case 73:

/* Line 1464 of yacc.c  */
#line 566 "parser.y"
    {
        (yyval.node) = (yyvsp[(1) - (1)].node);
    ;}
    break;

  case 74:

/* Line 1464 of yacc.c  */
#line 570 "parser.y"
    {
        (yyval.node) = makeBinary("||", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 75:

/* Line 1464 of yacc.c  */
#line 577 "parser.y"
    {
        (yyval.node) = (yyvsp[(1) - (1)].node);
    ;}
    break;

  case 76:

/* Line 1464 of yacc.c  */
#line 581 "parser.y"
    {
        (yyval.node) = makeBinary("&&", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 77:

/* Line 1464 of yacc.c  */
#line 588 "parser.y"
    {
        (yyval.node) = (yyvsp[(1) - (1)].node);
    ;}
    break;

  case 78:

/* Line 1464 of yacc.c  */
#line 592 "parser.y"
    {
        (yyval.node) = makeBinary("==", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 79:

/* Line 1464 of yacc.c  */
#line 596 "parser.y"
    {
        (yyval.node) = makeBinary("!=", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 80:

/* Line 1464 of yacc.c  */
#line 603 "parser.y"
    {
        (yyval.node) = (yyvsp[(1) - (1)].node);
    ;}
    break;

  case 81:

/* Line 1464 of yacc.c  */
#line 607 "parser.y"
    {
        (yyval.node) = makeBinary("<", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 82:

/* Line 1464 of yacc.c  */
#line 611 "parser.y"
    {
        (yyval.node) = makeBinary(">", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 83:

/* Line 1464 of yacc.c  */
#line 615 "parser.y"
    {
        (yyval.node) = makeBinary("<=", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 84:

/* Line 1464 of yacc.c  */
#line 619 "parser.y"
    {
        (yyval.node) = makeBinary(">=", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 85:

/* Line 1464 of yacc.c  */
#line 626 "parser.y"
    {
        (yyval.node) = (yyvsp[(1) - (1)].node);
    ;}
    break;

  case 86:

/* Line 1464 of yacc.c  */
#line 630 "parser.y"
    {
        (yyval.node) = makeBinary("+", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 87:

/* Line 1464 of yacc.c  */
#line 634 "parser.y"
    {
        (yyval.node) = makeBinary("-", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 88:

/* Line 1464 of yacc.c  */
#line 641 "parser.y"
    {
        (yyval.node) = (yyvsp[(1) - (1)].node);
    ;}
    break;

  case 89:

/* Line 1464 of yacc.c  */
#line 645 "parser.y"
    {
        (yyval.node) = makeBinary("*", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 90:

/* Line 1464 of yacc.c  */
#line 649 "parser.y"
    {
        (yyval.node) = makeBinary("/", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 91:

/* Line 1464 of yacc.c  */
#line 653 "parser.y"
    {
        (yyval.node) = makeBinary("%", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 92:

/* Line 1464 of yacc.c  */
#line 660 "parser.y"
    {
        (yyval.node) = (yyvsp[(1) - (1)].node);
    ;}
    break;

  case 93:

/* Line 1464 of yacc.c  */
#line 664 "parser.y"
    {
        (yyval.node) = createNode(NODE_UNARY, "!", lineNumber);
        (yyval.node)->left = (yyvsp[(2) - (2)].node);
    ;}
    break;

  case 94:

/* Line 1464 of yacc.c  */
#line 669 "parser.y"
    {
        (yyval.node) = createNode(NODE_UNARY, "-", lineNumber);
        (yyval.node)->left = (yyvsp[(2) - (2)].node);
    ;}
    break;

  case 95:

/* Line 1464 of yacc.c  */
#line 679 "parser.y"
    {
        (yyval.node) = (yyvsp[(1) - (1)].node);
    ;}
    break;

  case 96:

/* Line 1464 of yacc.c  */
#line 684 "parser.y"
    {
        (yyval.node) = createNode(NODE_ARRAY_ACCESS, (yyvsp[(1) - (4)].text), lineNumber);

        (yyval.node)->left =
            createNode(NODE_IDENTIFIER, (yyvsp[(1) - (4)].text), lineNumber);

        (yyval.node)->right = (yyvsp[(3) - (4)].node);
    ;}
    break;

  case 97:

/* Line 1464 of yacc.c  */
#line 694 "parser.y"
    {
        (yyval.node) = createNode(NODE_CALL, (yyvsp[(1) - (4)].text), lineNumber);
        (yyval.node)->arguments = (yyvsp[(3) - (4)].node);
    ;}
    break;

  case 98:

/* Line 1464 of yacc.c  */
#line 704 "parser.y"
    {
        (yyval.node) = createNode(NODE_NUMBER, (yyvsp[(1) - (1)].text), lineNumber);
    ;}
    break;

  case 99:

/* Line 1464 of yacc.c  */
#line 709 "parser.y"
    {
        (yyval.node) = createNode(NODE_STRING, (yyvsp[(1) - (1)].text), lineNumber);
    ;}
    break;

  case 100:

/* Line 1464 of yacc.c  */
#line 714 "parser.y"
    {
        (yyval.node) = createNode(NODE_CHAR, (yyvsp[(1) - (1)].text), lineNumber);
    ;}
    break;

  case 101:

/* Line 1464 of yacc.c  */
#line 719 "parser.y"
    {
        (yyval.node) = createNode(NODE_BOOLEAN, "true", lineNumber);
    ;}
    break;

  case 102:

/* Line 1464 of yacc.c  */
#line 724 "parser.y"
    {
        (yyval.node) = createNode(NODE_BOOLEAN, "false", lineNumber);
    ;}
    break;

  case 103:

/* Line 1464 of yacc.c  */
#line 729 "parser.y"
    {
        (yyval.node) = createNode(NODE_IDENTIFIER, (yyvsp[(1) - (1)].text), lineNumber);
    ;}
    break;

  case 104:

/* Line 1464 of yacc.c  */
#line 734 "parser.y"
    {
        (yyval.node) = (yyvsp[(2) - (3)].node);
    ;}
    break;

  case 105:

/* Line 1464 of yacc.c  */
#line 743 "parser.y"
    {
          (yyval.node) = NULL;
      ;}
    break;

  case 106:

/* Line 1464 of yacc.c  */
#line 747 "parser.y"
    {
          (yyval.node) = (yyvsp[(1) - (1)].node);
      ;}
    break;

  case 107:

/* Line 1464 of yacc.c  */
#line 754 "parser.y"
    {
        (yyval.node) = (yyvsp[(1) - (1)].node);
    ;}
    break;

  case 108:

/* Line 1464 of yacc.c  */
#line 758 "parser.y"
    {
        (yyval.node) = appendNode((yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;



/* Line 1464 of yacc.c  */
#line 2564 "parser.tab.c"
      default: break;
    }
  YY_SYMBOL_PRINT ("-> $$ =", yyr1[yyn], &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);

  *++yyvsp = yyval;

  /* Now `shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */

  yyn = yyr1[yyn];

  yystate = yypgoto[yyn - YYNTOKENS] + *yyssp;
  if (0 <= yystate && yystate <= YYLAST && yycheck[yystate] == *yyssp)
    yystate = yytable[yystate];
  else
    yystate = yydefgoto[yyn - YYNTOKENS];

  goto yynewstate;


/*------------------------------------.
| yyerrlab -- here on detecting error |
`------------------------------------*/
yyerrlab:
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
#if ! YYERROR_VERBOSE
      yyerror (YY_("syntax error"));
#else
      {
	YYSIZE_T yysize = yysyntax_error (0, yystate, yychar);
	if (yymsg_alloc < yysize && yymsg_alloc < YYSTACK_ALLOC_MAXIMUM)
	  {
	    YYSIZE_T yyalloc = 2 * yysize;
	    if (! (yysize <= yyalloc && yyalloc <= YYSTACK_ALLOC_MAXIMUM))
	      yyalloc = YYSTACK_ALLOC_MAXIMUM;
	    if (yymsg != yymsgbuf)
	      YYSTACK_FREE (yymsg);
	    yymsg = (char *) YYSTACK_ALLOC (yyalloc);
	    if (yymsg)
	      yymsg_alloc = yyalloc;
	    else
	      {
		yymsg = yymsgbuf;
		yymsg_alloc = sizeof yymsgbuf;
	      }
	  }

	if (0 < yysize && yysize <= yymsg_alloc)
	  {
	    (void) yysyntax_error (yymsg, yystate, yychar);
	    yyerror (yymsg);
	  }
	else
	  {
	    yyerror (YY_("syntax error"));
	    if (yysize != 0)
	      goto yyexhaustedlab;
	  }
      }
#endif
    }



  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
	 error, discard it.  */

      if (yychar <= YYEOF)
	{
	  /* Return failure if at end of input.  */
	  if (yychar == YYEOF)
	    YYABORT;
	}
      else
	{
	  yydestruct ("Error: discarding",
		      yytoken, &yylval);
	  yychar = YYEMPTY;
	}
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:

  /* Pacify compilers like GCC when the user code never invokes
     YYERROR and the label yyerrorlab therefore never appears in user
     code.  */
  if (/*CONSTCOND*/ 0)
     goto yyerrorlab;

  /* Do not reclaim the symbols of the rule which action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;	/* Each real token shifted decrements this.  */

  for (;;)
    {
      yyn = yypact[yystate];
      if (yyn != YYPACT_NINF)
	{
	  yyn += YYTERROR;
	  if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYTERROR)
	    {
	      yyn = yytable[yyn];
	      if (0 < yyn)
		break;
	    }
	}

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
	YYABORT;


      yydestruct ("Error: popping",
		  yystos[yystate], yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  *++yyvsp = yylval;


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", yystos[yyn], yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturn;

/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturn;

#if !defined(yyoverflow) || YYERROR_VERBOSE
/*-------------------------------------------------.
| yyexhaustedlab -- memory exhaustion comes here.  |
`-------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  /* Fall through.  */
#endif

yyreturn:
  if (yychar != YYEMPTY)
     yydestruct ("Cleanup: discarding lookahead",
		 yytoken, &yylval);
  /* Do not reclaim the symbols of the rule which action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
		  yystos[*yyssp], yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
#if YYERROR_VERBOSE
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
#endif
  /* Make sure YYID is used.  */
  return YYID (yyresult);
}



/* Line 1684 of yacc.c  */
#line 763 "parser.y"


void yyerror(const char *message)
{
    fprintf(stderr,
            "Syntax Error at line %d: %s\n",
            lineNumber,
            message);
}

