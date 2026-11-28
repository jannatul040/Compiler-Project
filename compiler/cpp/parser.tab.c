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
#include "ast.h"

extern int lineNumber;

ASTNode *root = NULL;

int yylex(void);
void yyerror(const char *message);

static ASTNode *appendNode(ASTNode *list, ASTNode *node) {
    if (!node) return list;
    if (!list) return node;

    ASTNode *current = list;
    while (current->next)
        current = current->next;

    current->next = node;
    return list;
}

static ASTNode *makeBinary(const char *op, ASTNode *left,
                           ASTNode *right) {
    ASTNode *node = createNode(NODE_BINARY, op, lineNumber);
    node->left = left;
    node->right = right;
    return node;
}

static ASTNode *makeAssignment(ASTNode *left, ASTNode *right) {
    ASTNode *node = createNode(NODE_ASSIGNMENT, "=", lineNumber);
    node->left = left;
    node->right = right;
    return node;
}

static ASTNode *makeDeclaration(const char *type,
                                ASTNode *identifier,
                                ASTNode *initializer) {
    ASTNode *node = createNode(NODE_DECLARATION, type, lineNumber);
    node->left = identifier;
    node->right = initializer;
    return node;
}

static ASTNode *makePrint(ASTNode *expression) {
    ASTNode *node = createNode(NODE_PRINT, "print", lineNumber);
    node->left = expression;
    return node;
}

static ASTNode *makeInput(const char *name) {
    ASTNode *node = createNode(NODE_INPUT, "input", lineNumber);
    node->left = createNode(NODE_IDENTIFIER, name, lineNumber);
    return node;
}


/* Line 189 of yacc.c  */
#line 135 "parser.tab.c"

/* Enabling traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif

/* Enabling verbose error messages.  */
#ifdef YYERROR_VERBOSE
# undef YYERROR_VERBOSE
# define YYERROR_VERBOSE 1
#else
# define YYERROR_VERBOSE 1
#endif

/* Enabling the token table.  */
#ifndef YYTOKEN_TABLE
# define YYTOKEN_TABLE 0
#endif

/* "%code requires" blocks.  */

/* Line 209 of yacc.c  */
#line 64 "parser.y"

    #include "../ast.h"



/* Line 209 of yacc.c  */
#line 165 "parser.tab.c"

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

/* Line 214 of yacc.c  */
#line 70 "parser.y"

    ASTNode *node;
    char *text;



/* Line 214 of yacc.c  */
#line 259 "parser.tab.c"
} YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
#endif


/* Copy the second part of user declarations.  */


/* Line 264 of yacc.c  */
#line 271 "parser.tab.c"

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
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   500

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  71
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  30
/* YYNRULES -- Number of rules.  */
#define YYNRULES  98
/* YYNRULES -- Number of states.  */
#define YYNSTATES  189

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   325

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
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    70
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const yytype_uint16 yyprhs[] =
{
       0,     0,     3,     6,     7,    10,    16,    17,    20,    22,
      24,    27,    29,    31,    33,    35,    37,    39,    41,    43,
      45,    49,    52,    55,    58,    60,    62,    66,    68,    70,
      72,    74,    76,    78,    80,    84,    90,    97,   101,   104,
     107,   113,   118,   120,   124,   126,   128,   134,   139,   141,
     145,   151,   159,   165,   173,   183,   184,   187,   192,   194,
     195,   197,   204,   205,   207,   209,   213,   216,   220,   222,
     224,   226,   228,   230,   232,   237,   242,   246,   252,   254,
     258,   262,   266,   270,   274,   278,   282,   286,   290,   294,
     298,   302,   306,   309,   312,   316,   317,   319,   321
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int8 yyrhs[] =
{
      72,     0,    -1,    73,    74,    -1,    -1,    73,     3,    -1,
      73,     4,     5,     6,    56,    -1,    -1,    74,    75,    -1,
      78,    -1,    79,    -1,    80,    56,    -1,    81,    -1,    85,
      -1,    82,    -1,    87,    -1,    88,    -1,    89,    -1,    90,
      -1,    93,    -1,    97,    -1,    30,    98,    56,    -1,    30,
      56,    -1,    28,    56,    -1,    29,    56,    -1,    76,    -1,
      56,    -1,    61,    74,    62,    -1,    12,    -1,    13,    -1,
      14,    -1,    15,    -1,    16,    -1,    17,    -1,    18,    -1,
      77,    66,    56,    -1,    77,    66,    52,    98,    56,    -1,
      77,    66,    63,    65,    64,    56,    -1,    66,    52,    98,
      -1,    66,    53,    -1,    66,    54,    -1,    24,    59,    98,
      60,    56,    -1,     7,    10,    83,    56,    -1,    84,    -1,
      83,    10,    84,    -1,    98,    -1,     9,    -1,    25,    59,
      66,    60,    56,    -1,     8,    11,    86,    56,    -1,    66,
      -1,    86,    11,    66,    -1,    19,    59,    98,    60,    75,
      -1,    19,    59,    98,    60,    75,    20,    75,    -1,    21,
      59,    98,    60,    75,    -1,    22,    75,    21,    59,    98,
      60,    56,    -1,    23,    59,    91,    56,    98,    56,    92,
      60,    75,    -1,    -1,    77,    66,    -1,    77,    66,    52,
      98,    -1,    80,    -1,    -1,    80,    -1,    77,    66,    59,
      94,    60,    76,    -1,    -1,    95,    -1,    96,    -1,    95,
      57,    96,    -1,    77,    66,    -1,    31,    66,    76,    -1,
      65,    -1,    67,    -1,    68,    -1,    26,    -1,    27,    -1,
      66,    -1,    66,    59,    99,    60,    -1,    66,    63,    98,
      64,    -1,    98,    55,    66,    -1,    36,    66,    59,    99,
      60,    -1,    37,    -1,    98,    38,    98,    -1,    98,    39,
      98,    -1,    98,    40,    98,    -1,    98,    41,    98,    -1,
      98,    42,    98,    -1,    98,    43,    98,    -1,    98,    44,
      98,    -1,    98,    47,    98,    -1,    98,    48,    98,    -1,
      98,    45,    98,    -1,    98,    46,    98,    -1,    98,    49,
      98,    -1,    98,    50,    98,    -1,    51,    98,    -1,    39,
      98,    -1,    59,    98,    60,    -1,    -1,   100,    -1,    98,
      -1,   100,    57,    98,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,   131,   131,   139,   142,   146,   153,   156,   163,   164,
     165,   166,   167,   168,   169,   170,   171,   172,   173,   174,
     175,   180,   184,   188,   192,   193,   200,   208,   209,   210,
     211,   212,   213,   214,   218,   223,   231,   241,   246,   256,
     269,   278,   285,   289,   296,   300,   309,   313,   320,   324,
     331,   337,   347,   356,   365,   376,   379,   384,   389,   393,
     396,   400,   410,   413,   420,   424,   431,   439,   447,   451,
     455,   459,   463,   467,   471,   476,   481,   486,   491,   495,
     499,   503,   507,   511,   515,   519,   523,   527,   531,   535,
     539,   543,   547,   552,   557,   564,   567,   574,   578
};
#endif

#if YYDEBUG || YYERROR_VERBOSE || YYTOKEN_TABLE
/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "INCLUDE", "USING", "NAMESPACE", "STD",
  "COUT", "CIN", "ENDL", "OUTPUT_OP", "INPUT_OP", "INT", "FLOAT", "DOUBLE",
  "BOOL", "CHAR", "STRING", "VOID", "IF", "ELSE", "WHILE", "DO", "FOR",
  "PRINT", "INPUT", "TRUE", "FALSE", "BREAK", "CONTINUE", "RETURN",
  "CLASS", "PUBLIC", "PRIVATE", "PROTECTED", "STATIC", "NEW", "THIS",
  "PLUS", "MINUS", "MULTIPLY", "DIVIDE", "MODULO", "EQ", "NE", "LE", "GE",
  "LT", "GT", "AND", "OR", "NOT", "ASSIGN", "INC", "DEC", "DOT",
  "SEMICOLON", "COMMA", "COLON", "LPAREN", "RPAREN", "LBRACE", "RBRACE",
  "LBRACKET", "RBRACKET", "NUMBER_TOKEN", "IDENTIFIER_TOKEN",
  "STRING_TOKEN", "CHAR_TOKEN", "UMINUS", "LOWER_THAN_ELSE", "$accept",
  "program", "preprocessor", "statements", "statement", "block", "type",
  "declaration", "array_declaration", "assignment", "print_statement",
  "output_statement", "output_items", "output_item", "input_statement",
  "input_items", "if_statement", "while_statement", "do_statement",
  "for_statement", "for_init", "for_update", "function_declaration",
  "parameters", "parameter_list", "parameter", "class_declaration",
  "expression", "arguments", "argument_list", 0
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
     315,   316,   317,   318,   319,   320,   321,   322,   323,   324,
     325
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint8 yyr1[] =
{
       0,    71,    72,    73,    73,    73,    74,    74,    75,    75,
      75,    75,    75,    75,    75,    75,    75,    75,    75,    75,
      75,    75,    75,    75,    75,    75,    76,    77,    77,    77,
      77,    77,    77,    77,    78,    78,    79,    80,    80,    80,
      81,    82,    83,    83,    84,    84,    85,    85,    86,    86,
      87,    87,    88,    89,    90,    91,    91,    91,    91,    92,
      92,    93,    94,    94,    95,    95,    96,    97,    98,    98,
      98,    98,    98,    98,    98,    98,    98,    98,    98,    98,
      98,    98,    98,    98,    98,    98,    98,    98,    98,    98,
      98,    98,    98,    98,    98,    99,    99,   100,   100
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,     2,     0,     2,     5,     0,     2,     1,     1,
       2,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       3,     2,     2,     2,     1,     1,     3,     1,     1,     1,
       1,     1,     1,     1,     3,     5,     6,     3,     2,     2,
       5,     4,     1,     3,     1,     1,     5,     4,     1,     3,
       5,     7,     5,     7,     9,     0,     2,     4,     1,     0,
       1,     6,     0,     1,     1,     3,     2,     3,     1,     1,
       1,     1,     1,     1,     4,     4,     3,     5,     1,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     2,     2,     3,     0,     1,     1,     3
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       3,     0,     6,     1,     4,     0,     2,     0,     0,     0,
      27,    28,    29,    30,    31,    32,    33,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    25,     6,     0,
       7,    24,     0,     8,     9,     0,    11,    13,    12,    14,
      15,    16,    17,    18,    19,     0,     0,     0,     0,     0,
       0,    55,     0,     0,    22,    23,    71,    72,     0,    78,
       0,     0,    21,     0,    68,    73,    69,    70,     0,     0,
       0,     0,    38,    39,     0,    10,     5,    45,     0,    42,
      44,    48,     0,     0,     0,     0,     0,    58,     0,     0,
       0,     0,    93,    92,     0,    95,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    20,    67,    26,    37,     0,    34,    62,     0,     0,
      41,     0,    47,     0,     0,     0,    56,     0,     0,     0,
      95,    94,    97,     0,    96,     0,    79,    80,    81,    82,
      83,    84,    85,    88,    89,    86,    87,    90,    91,    76,
       0,     0,     0,    63,    64,     0,    43,    49,    50,    52,
       0,     0,     0,    40,    46,     0,    74,     0,    75,    35,
      66,     0,     0,     0,     0,     0,    57,    59,    77,    98,
      61,    65,    36,    51,    53,    60,     0,     0,    54
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,     1,     2,     6,    30,    31,    32,    33,    34,    35,
      36,    37,    78,    79,    38,    82,    39,    40,    41,    42,
      88,   186,    43,   152,   153,   154,    44,    80,   133,   134
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -65
static const yytype_int16 yypact[] =
{
     -65,     4,     3,   -65,   -65,    10,   157,    20,     6,    16,
     -65,   -65,   -65,   -65,   -65,   -65,   -65,   -25,   -21,   157,
     -13,    -3,    11,    30,    31,    82,    22,   -65,   -65,   -12,
     -65,   -65,    24,   -65,   -65,    38,   -65,   -65,   -65,   -65,
     -65,   -65,   -65,   -65,   -65,    39,   168,    33,   163,   163,
      96,    -4,   163,    54,   -65,   -65,   -65,   -65,    56,   -65,
     163,   163,   -65,   163,   -65,   -30,   -65,   -65,   341,    62,
      36,   163,   -65,   -65,    37,   -65,   -65,   -65,     7,   -65,
     398,   -65,    12,   226,   249,    66,    60,   -65,    71,   272,
      69,    72,    75,    75,   295,   163,   163,   163,   163,   163,
     163,   163,   163,   163,   163,   163,   163,   163,   163,   163,
      68,   -65,   -65,   -65,   398,   163,   -65,    98,    67,   168,
     -65,    70,   -65,   157,   157,   163,    83,   163,    84,    86,
     163,   -65,   398,    79,    87,   199,   -10,   -10,    75,    75,
      75,   445,   445,   -20,   -20,   -20,   -20,   434,   416,   -65,
     360,    80,    85,    94,   -65,    88,   -65,   -65,   133,   -65,
     318,   163,   379,   -65,   -65,    97,   -65,   163,   -65,   -65,
     -65,    62,    98,   100,   157,   102,   398,    93,   -65,   398,
     -65,   -65,   -65,   -65,   -65,   -65,   101,   157,   -65
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -65,   -65,   -65,   126,   -19,   -64,   -48,   -65,   -65,   -49,
     -65,   -65,   -65,    41,   -65,   -65,   -65,   -65,   -65,   -65,
     -65,   -65,   -65,   -65,   -65,    -9,   -65,   -24,    32,   -65
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -1
static const yytype_uint8 yytable[] =
{
      50,    68,    87,    86,     3,   112,     4,     5,    10,    11,
      12,    13,    14,    15,    16,     7,    46,   119,    97,    98,
      99,   100,   101,   121,    83,    84,    45,    47,    89,    95,
      99,   100,   101,    96,    48,   110,    92,    93,    49,    94,
      71,    72,    73,     8,     9,   110,    51,   114,    10,    11,
      12,    13,    14,    15,    16,    17,    52,    18,    19,    20,
      21,    22,    29,   120,    23,    24,    25,    26,   122,   151,
      53,   132,   135,   136,   137,   138,   139,   140,   141,   142,
     143,   144,   145,   146,   147,   148,    54,    55,    69,   115,
      74,   150,    27,   116,    75,    76,   117,    28,   113,    81,
     118,   160,    29,   162,   158,   159,   132,   180,    56,    57,
      10,    11,    12,    13,    14,    15,    16,    85,    58,    59,
      90,    60,    91,    28,   151,   125,   126,   127,   185,   129,
     110,   130,   155,    61,   149,   161,   157,   176,    62,   166,
     163,    63,   164,   179,   167,   171,   170,    64,    65,    66,
      67,   172,   173,   174,    70,   183,   182,   178,   184,    29,
     156,   187,   165,   181,     8,     9,     0,     0,   188,    10,
      11,    12,    13,    14,    15,    16,    17,    77,    18,    19,
      20,    21,    22,     0,     0,    23,    24,    25,    26,    56,
      57,     0,     0,     0,    56,    57,     0,     0,     0,    58,
      59,     0,    60,     0,    58,    59,     0,    60,     0,     0,
       0,     0,     0,    27,    61,     0,     0,     0,    28,    61,
       0,     0,    63,    29,     0,     0,     0,    63,    64,    65,
      66,    67,     0,    64,    65,    66,    67,    97,    98,    99,
     100,   101,   102,   103,   104,   105,   106,   107,   108,   109,
       0,     0,     0,     0,   110,     0,     0,     0,     0,     0,
       0,     0,     0,   168,    97,    98,    99,   100,   101,   102,
     103,   104,   105,   106,   107,   108,   109,     0,     0,     0,
       0,   110,     0,     0,     0,     0,   123,    97,    98,    99,
     100,   101,   102,   103,   104,   105,   106,   107,   108,   109,
       0,     0,     0,     0,   110,     0,     0,     0,     0,   124,
      97,    98,    99,   100,   101,   102,   103,   104,   105,   106,
     107,   108,   109,     0,     0,     0,     0,   110,     0,     0,
       0,     0,   128,    97,    98,    99,   100,   101,   102,   103,
     104,   105,   106,   107,   108,   109,     0,     0,     0,     0,
     110,     0,     0,     0,     0,   131,    97,    98,    99,   100,
     101,   102,   103,   104,   105,   106,   107,   108,   109,     0,
       0,     0,     0,   110,     0,     0,     0,     0,   175,    97,
      98,    99,   100,   101,   102,   103,   104,   105,   106,   107,
     108,   109,     0,     0,     0,     0,   110,   111,    97,    98,
      99,   100,   101,   102,   103,   104,   105,   106,   107,   108,
     109,     0,     0,     0,     0,   110,   169,    97,    98,    99,
     100,   101,   102,   103,   104,   105,   106,   107,   108,   109,
       0,     0,     0,     0,   110,   177,    97,    98,    99,   100,
     101,   102,   103,   104,   105,   106,   107,   108,   109,     0,
       0,     0,     0,   110,    97,    98,    99,   100,   101,   102,
     103,   104,   105,   106,   107,   108,     0,     0,     0,     0,
       0,   110,    97,    98,    99,   100,   101,   102,   103,   104,
     105,   106,   107,    97,    98,    99,   100,   101,     0,   110,
     104,   105,   106,   107,     0,     0,     0,     0,     0,     0,
     110
};

static const yytype_int16 yycheck[] =
{
      19,    25,    51,    51,     0,    69,     3,     4,    12,    13,
      14,    15,    16,    17,    18,     5,    10,    10,    38,    39,
      40,    41,    42,    11,    48,    49,     6,    11,    52,    59,
      40,    41,    42,    63,    59,    55,    60,    61,    59,    63,
      52,    53,    54,     7,     8,    55,    59,    71,    12,    13,
      14,    15,    16,    17,    18,    19,    59,    21,    22,    23,
      24,    25,    66,    56,    28,    29,    30,    31,    56,   117,
      59,    95,    96,    97,    98,    99,   100,   101,   102,   103,
     104,   105,   106,   107,   108,   109,    56,    56,    66,    52,
      66,   115,    56,    56,    56,    56,    59,    61,    62,    66,
      63,   125,    66,   127,   123,   124,   130,   171,    26,    27,
      12,    13,    14,    15,    16,    17,    18,    21,    36,    37,
      66,    39,    66,    61,   172,    59,    66,    56,   177,    60,
      55,    59,    65,    51,    66,    52,    66,   161,    56,    60,
      56,    59,    56,   167,    57,    60,    66,    65,    66,    67,
      68,    57,    64,    20,    28,   174,    56,    60,    56,    66,
     119,    60,   130,   172,     7,     8,    -1,    -1,   187,    12,
      13,    14,    15,    16,    17,    18,    19,     9,    21,    22,
      23,    24,    25,    -1,    -1,    28,    29,    30,    31,    26,
      27,    -1,    -1,    -1,    26,    27,    -1,    -1,    -1,    36,
      37,    -1,    39,    -1,    36,    37,    -1,    39,    -1,    -1,
      -1,    -1,    -1,    56,    51,    -1,    -1,    -1,    61,    51,
      -1,    -1,    59,    66,    -1,    -1,    -1,    59,    65,    66,
      67,    68,    -1,    65,    66,    67,    68,    38,    39,    40,
      41,    42,    43,    44,    45,    46,    47,    48,    49,    50,
      -1,    -1,    -1,    -1,    55,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    64,    38,    39,    40,    41,    42,    43,
      44,    45,    46,    47,    48,    49,    50,    -1,    -1,    -1,
      -1,    55,    -1,    -1,    -1,    -1,    60,    38,    39,    40,
      41,    42,    43,    44,    45,    46,    47,    48,    49,    50,
      -1,    -1,    -1,    -1,    55,    -1,    -1,    -1,    -1,    60,
      38,    39,    40,    41,    42,    43,    44,    45,    46,    47,
      48,    49,    50,    -1,    -1,    -1,    -1,    55,    -1,    -1,
      -1,    -1,    60,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    -1,    -1,    -1,    -1,
      55,    -1,    -1,    -1,    -1,    60,    38,    39,    40,    41,
      42,    43,    44,    45,    46,    47,    48,    49,    50,    -1,
      -1,    -1,    -1,    55,    -1,    -1,    -1,    -1,    60,    38,
      39,    40,    41,    42,    43,    44,    45,    46,    47,    48,
      49,    50,    -1,    -1,    -1,    -1,    55,    56,    38,    39,
      40,    41,    42,    43,    44,    45,    46,    47,    48,    49,
      50,    -1,    -1,    -1,    -1,    55,    56,    38,    39,    40,
      41,    42,    43,    44,    45,    46,    47,    48,    49,    50,
      -1,    -1,    -1,    -1,    55,    56,    38,    39,    40,    41,
      42,    43,    44,    45,    46,    47,    48,    49,    50,    -1,
      -1,    -1,    -1,    55,    38,    39,    40,    41,    42,    43,
      44,    45,    46,    47,    48,    49,    -1,    -1,    -1,    -1,
      -1,    55,    38,    39,    40,    41,    42,    43,    44,    45,
      46,    47,    48,    38,    39,    40,    41,    42,    -1,    55,
      45,    46,    47,    48,    -1,    -1,    -1,    -1,    -1,    -1,
      55
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,    72,    73,     0,     3,     4,    74,     5,     7,     8,
      12,    13,    14,    15,    16,    17,    18,    19,    21,    22,
      23,    24,    25,    28,    29,    30,    31,    56,    61,    66,
      75,    76,    77,    78,    79,    80,    81,    82,    85,    87,
      88,    89,    90,    93,    97,     6,    10,    11,    59,    59,
      75,    59,    59,    59,    56,    56,    26,    27,    36,    37,
      39,    51,    56,    59,    65,    66,    67,    68,    98,    66,
      74,    52,    53,    54,    66,    56,    56,     9,    83,    84,
      98,    66,    86,    98,    98,    21,    77,    80,    91,    98,
      66,    66,    98,    98,    98,    59,    63,    38,    39,    40,
      41,    42,    43,    44,    45,    46,    47,    48,    49,    50,
      55,    56,    76,    62,    98,    52,    56,    59,    63,    10,
      56,    11,    56,    60,    60,    59,    66,    56,    60,    60,
      59,    60,    98,    99,   100,    98,    98,    98,    98,    98,
      98,    98,    98,    98,    98,    98,    98,    98,    98,    66,
      98,    77,    94,    95,    96,    65,    84,    66,    75,    75,
      98,    52,    98,    56,    56,    99,    60,    57,    64,    56,
      66,    60,    57,    64,    20,    60,    98,    56,    60,    98,
      76,    96,    56,    75,    56,    80,    92,    60,    75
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
#line 132 "parser.y"
    {
        root = createNode(NODE_PROGRAM, "Program", lineNumber);
        root->body = (yyvsp[(2) - (2)].node);
    ;}
    break;

  case 3:

/* Line 1464 of yacc.c  */
#line 139 "parser.y"
    {
        (yyval.node) = NULL;
    ;}
    break;

  case 4:

/* Line 1464 of yacc.c  */
#line 143 "parser.y"
    {
        (yyval.node) = (yyvsp[(1) - (2)].node);
    ;}
    break;

  case 5:

/* Line 1464 of yacc.c  */
#line 147 "parser.y"
    {
        (yyval.node) = (yyvsp[(1) - (5)].node);
    ;}
    break;

  case 6:

/* Line 1464 of yacc.c  */
#line 153 "parser.y"
    {
        (yyval.node) = NULL;
    ;}
    break;

  case 7:

/* Line 1464 of yacc.c  */
#line 157 "parser.y"
    {
        (yyval.node) = appendNode((yyvsp[(1) - (2)].node), (yyvsp[(2) - (2)].node));
    ;}
    break;

  case 20:

/* Line 1464 of yacc.c  */
#line 176 "parser.y"
    {
        (yyval.node) = createNode(NODE_RETURN, "return", lineNumber);
        (yyval.node)->left = (yyvsp[(2) - (3)].node);
    ;}
    break;

  case 21:

/* Line 1464 of yacc.c  */
#line 181 "parser.y"
    {
        (yyval.node) = createNode(NODE_RETURN, "return", lineNumber);
    ;}
    break;

  case 22:

/* Line 1464 of yacc.c  */
#line 185 "parser.y"
    {
        (yyval.node) = createNode(NODE_BREAK, "break", lineNumber);
    ;}
    break;

  case 23:

/* Line 1464 of yacc.c  */
#line 189 "parser.y"
    {
        (yyval.node) = createNode(NODE_CONTINUE, "continue", lineNumber);
    ;}
    break;

  case 25:

/* Line 1464 of yacc.c  */
#line 194 "parser.y"
    {
        (yyval.node) = createNode(NODE_EMPTY, "", lineNumber);
    ;}
    break;

  case 26:

/* Line 1464 of yacc.c  */
#line 201 "parser.y"
    {
        (yyval.node) = createNode(NODE_BLOCK, "Block", lineNumber);
        (yyval.node)->body = (yyvsp[(2) - (3)].node);
    ;}
    break;

  case 27:

/* Line 1464 of yacc.c  */
#line 208 "parser.y"
    { (yyval.text) = "int"; ;}
    break;

  case 28:

/* Line 1464 of yacc.c  */
#line 209 "parser.y"
    { (yyval.text) = "float"; ;}
    break;

  case 29:

/* Line 1464 of yacc.c  */
#line 210 "parser.y"
    { (yyval.text) = "double"; ;}
    break;

  case 30:

/* Line 1464 of yacc.c  */
#line 211 "parser.y"
    { (yyval.text) = "bool"; ;}
    break;

  case 31:

/* Line 1464 of yacc.c  */
#line 212 "parser.y"
    { (yyval.text) = "char"; ;}
    break;

  case 32:

/* Line 1464 of yacc.c  */
#line 213 "parser.y"
    { (yyval.text) = "string"; ;}
    break;

  case 33:

/* Line 1464 of yacc.c  */
#line 214 "parser.y"
    { (yyval.text) = "void"; ;}
    break;

  case 34:

/* Line 1464 of yacc.c  */
#line 219 "parser.y"
    {
        ASTNode *id = createNode(NODE_IDENTIFIER, (yyvsp[(2) - (3)].text), lineNumber);
        (yyval.node) = makeDeclaration((yyvsp[(1) - (3)].text), id, NULL);
    ;}
    break;

  case 35:

/* Line 1464 of yacc.c  */
#line 224 "parser.y"
    {
        ASTNode *id = createNode(NODE_IDENTIFIER, (yyvsp[(2) - (5)].text), lineNumber);
        (yyval.node) = makeDeclaration((yyvsp[(1) - (5)].text), id, (yyvsp[(4) - (5)].node));
    ;}
    break;

  case 36:

/* Line 1464 of yacc.c  */
#line 232 "parser.y"
    {
        ASTNode *id = createNode(NODE_IDENTIFIER, (yyvsp[(2) - (6)].text), lineNumber);
        (yyval.node) = makeDeclaration((yyvsp[(1) - (6)].text), id, NULL);
        (yyval.node)->isArray = 1;
        (yyval.node)->arraySize = atoi((yyvsp[(4) - (6)].text));
    ;}
    break;

  case 37:

/* Line 1464 of yacc.c  */
#line 242 "parser.y"
    {
        ASTNode *id = createNode(NODE_IDENTIFIER, (yyvsp[(1) - (3)].text), lineNumber);
        (yyval.node) = makeAssignment(id, (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 38:

/* Line 1464 of yacc.c  */
#line 247 "parser.y"
    {
        ASTNode *id = createNode(NODE_IDENTIFIER, (yyvsp[(1) - (2)].text), lineNumber);
        ASTNode *one = createNode(NODE_NUMBER, "1", lineNumber);
        ASTNode *sum = makeBinary("+", id, one);

        (yyval.node) = makeAssignment(
            createNode(NODE_IDENTIFIER, (yyvsp[(1) - (2)].text), lineNumber), sum
        );
    ;}
    break;

  case 39:

/* Line 1464 of yacc.c  */
#line 257 "parser.y"
    {
        ASTNode *id = createNode(NODE_IDENTIFIER, (yyvsp[(1) - (2)].text), lineNumber);
        ASTNode *one = createNode(NODE_NUMBER, "1", lineNumber);
        ASTNode *difference = makeBinary("-", id, one);

        (yyval.node) = makeAssignment(
            createNode(NODE_IDENTIFIER, (yyvsp[(1) - (2)].text), lineNumber), difference
        );
    ;}
    break;

  case 40:

/* Line 1464 of yacc.c  */
#line 270 "parser.y"
    {
        (yyval.node) = makePrint((yyvsp[(3) - (5)].node));
    ;}
    break;

  case 41:

/* Line 1464 of yacc.c  */
#line 279 "parser.y"
    {
        (yyval.node) = (yyvsp[(3) - (4)].node);
    ;}
    break;

  case 42:

/* Line 1464 of yacc.c  */
#line 286 "parser.y"
    {
        (yyval.node) = makePrint((yyvsp[(1) - (1)].node));
    ;}
    break;

  case 43:

/* Line 1464 of yacc.c  */
#line 290 "parser.y"
    {
        (yyval.node) = appendNode((yyvsp[(1) - (3)].node), makePrint((yyvsp[(3) - (3)].node)));
    ;}
    break;

  case 44:

/* Line 1464 of yacc.c  */
#line 297 "parser.y"
    {
        (yyval.node) = (yyvsp[(1) - (1)].node);
    ;}
    break;

  case 45:

/* Line 1464 of yacc.c  */
#line 301 "parser.y"
    {
        (yyval.node) = createNode(NODE_STRING, "\"\\n\"", lineNumber);
    ;}
    break;

  case 46:

/* Line 1464 of yacc.c  */
#line 310 "parser.y"
    {
        (yyval.node) = makeInput((yyvsp[(3) - (5)].text));
    ;}
    break;

  case 47:

/* Line 1464 of yacc.c  */
#line 314 "parser.y"
    {
        (yyval.node) = (yyvsp[(3) - (4)].node);
    ;}
    break;

  case 48:

/* Line 1464 of yacc.c  */
#line 321 "parser.y"
    {
        (yyval.node) = makeInput((yyvsp[(1) - (1)].text));
    ;}
    break;

  case 49:

/* Line 1464 of yacc.c  */
#line 325 "parser.y"
    {
        (yyval.node) = appendNode((yyvsp[(1) - (3)].node), makeInput((yyvsp[(3) - (3)].text)));
    ;}
    break;

  case 50:

/* Line 1464 of yacc.c  */
#line 332 "parser.y"
    {
        (yyval.node) = createNode(NODE_IF, "if", lineNumber);
        (yyval.node)->condition = (yyvsp[(3) - (5)].node);
        (yyval.node)->body = (yyvsp[(5) - (5)].node);
    ;}
    break;

  case 51:

/* Line 1464 of yacc.c  */
#line 338 "parser.y"
    {
        (yyval.node) = createNode(NODE_IF, "if-else", lineNumber);
        (yyval.node)->condition = (yyvsp[(3) - (7)].node);
        (yyval.node)->body = (yyvsp[(5) - (7)].node);
        (yyval.node)->elseBody = (yyvsp[(7) - (7)].node);
    ;}
    break;

  case 52:

/* Line 1464 of yacc.c  */
#line 348 "parser.y"
    {
        (yyval.node) = createNode(NODE_WHILE, "while", lineNumber);
        (yyval.node)->condition = (yyvsp[(3) - (5)].node);
        (yyval.node)->body = (yyvsp[(5) - (5)].node);
    ;}
    break;

  case 53:

/* Line 1464 of yacc.c  */
#line 357 "parser.y"
    {
        (yyval.node) = createNode(NODE_DO_WHILE, "do-while", lineNumber);
        (yyval.node)->body = (yyvsp[(2) - (7)].node);
        (yyval.node)->condition = (yyvsp[(5) - (7)].node);
    ;}
    break;

  case 54:

/* Line 1464 of yacc.c  */
#line 366 "parser.y"
    {
        (yyval.node) = createNode(NODE_FOR, "for", lineNumber);
        (yyval.node)->init = (yyvsp[(3) - (9)].node);
        (yyval.node)->condition = (yyvsp[(5) - (9)].node);
        (yyval.node)->update = (yyvsp[(7) - (9)].node);
        (yyval.node)->body = (yyvsp[(9) - (9)].node);
    ;}
    break;

  case 55:

/* Line 1464 of yacc.c  */
#line 376 "parser.y"
    {
        (yyval.node) = NULL;
    ;}
    break;

  case 56:

/* Line 1464 of yacc.c  */
#line 380 "parser.y"
    {
        ASTNode *id = createNode(NODE_IDENTIFIER, (yyvsp[(2) - (2)].text), lineNumber);
        (yyval.node) = makeDeclaration((yyvsp[(1) - (2)].text), id, NULL);
    ;}
    break;

  case 57:

/* Line 1464 of yacc.c  */
#line 385 "parser.y"
    {
        ASTNode *id = createNode(NODE_IDENTIFIER, (yyvsp[(2) - (4)].text), lineNumber);
        (yyval.node) = makeDeclaration((yyvsp[(1) - (4)].text), id, (yyvsp[(4) - (4)].node));
    ;}
    break;

  case 59:

/* Line 1464 of yacc.c  */
#line 393 "parser.y"
    {
        (yyval.node) = NULL;
    ;}
    break;

  case 61:

/* Line 1464 of yacc.c  */
#line 401 "parser.y"
    {
        (yyval.node) = createNode(NODE_FUNCTION, (yyvsp[(2) - (6)].text), lineNumber);
        strcpy((yyval.node)->dataType, (yyvsp[(1) - (6)].text));
        (yyval.node)->parameters = (yyvsp[(4) - (6)].node);
        (yyval.node)->body = (yyvsp[(6) - (6)].node);
    ;}
    break;

  case 62:

/* Line 1464 of yacc.c  */
#line 410 "parser.y"
    {
        (yyval.node) = NULL;
    ;}
    break;

  case 63:

/* Line 1464 of yacc.c  */
#line 414 "parser.y"
    {
        (yyval.node) = (yyvsp[(1) - (1)].node);
    ;}
    break;

  case 64:

/* Line 1464 of yacc.c  */
#line 421 "parser.y"
    {
        (yyval.node) = (yyvsp[(1) - (1)].node);
    ;}
    break;

  case 65:

/* Line 1464 of yacc.c  */
#line 425 "parser.y"
    {
        (yyval.node) = appendNode((yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 66:

/* Line 1464 of yacc.c  */
#line 432 "parser.y"
    {
        (yyval.node) = createNode(NODE_PARAMETER, (yyvsp[(1) - (2)].text), lineNumber);
        (yyval.node)->left = createNode(NODE_IDENTIFIER, (yyvsp[(2) - (2)].text), lineNumber);
    ;}
    break;

  case 67:

/* Line 1464 of yacc.c  */
#line 440 "parser.y"
    {
        (yyval.node) = createNode(NODE_CLASS, (yyvsp[(2) - (3)].text), lineNumber);
        (yyval.node)->body = (yyvsp[(3) - (3)].node);
    ;}
    break;

  case 68:

/* Line 1464 of yacc.c  */
#line 448 "parser.y"
    {
        (yyval.node) = createNode(NODE_NUMBER, (yyvsp[(1) - (1)].text), lineNumber);
    ;}
    break;

  case 69:

/* Line 1464 of yacc.c  */
#line 452 "parser.y"
    {
        (yyval.node) = createNode(NODE_STRING, (yyvsp[(1) - (1)].text), lineNumber);
    ;}
    break;

  case 70:

/* Line 1464 of yacc.c  */
#line 456 "parser.y"
    {
        (yyval.node) = createNode(NODE_CHAR, (yyvsp[(1) - (1)].text), lineNumber);
    ;}
    break;

  case 71:

/* Line 1464 of yacc.c  */
#line 460 "parser.y"
    {
        (yyval.node) = createNode(NODE_BOOLEAN, "true", lineNumber);
    ;}
    break;

  case 72:

/* Line 1464 of yacc.c  */
#line 464 "parser.y"
    {
        (yyval.node) = createNode(NODE_BOOLEAN, "false", lineNumber);
    ;}
    break;

  case 73:

/* Line 1464 of yacc.c  */
#line 468 "parser.y"
    {
        (yyval.node) = createNode(NODE_IDENTIFIER, (yyvsp[(1) - (1)].text), lineNumber);
    ;}
    break;

  case 74:

/* Line 1464 of yacc.c  */
#line 472 "parser.y"
    {
        (yyval.node) = createNode(NODE_CALL, (yyvsp[(1) - (4)].text), lineNumber);
        (yyval.node)->arguments = (yyvsp[(3) - (4)].node);
    ;}
    break;

  case 75:

/* Line 1464 of yacc.c  */
#line 477 "parser.y"
    {
        (yyval.node) = createNode(NODE_ARRAY_ACCESS, (yyvsp[(1) - (4)].text), lineNumber);
        (yyval.node)->left = (yyvsp[(3) - (4)].node);
    ;}
    break;

  case 76:

/* Line 1464 of yacc.c  */
#line 482 "parser.y"
    {
        (yyval.node) = createNode(NODE_MEMBER_ACCESS, (yyvsp[(3) - (3)].text), lineNumber);
        (yyval.node)->left = (yyvsp[(1) - (3)].node);
    ;}
    break;

  case 77:

/* Line 1464 of yacc.c  */
#line 487 "parser.y"
    {
        (yyval.node) = createNode(NODE_NEW, (yyvsp[(2) - (5)].text), lineNumber);
        (yyval.node)->arguments = (yyvsp[(4) - (5)].node);
    ;}
    break;

  case 78:

/* Line 1464 of yacc.c  */
#line 492 "parser.y"
    {
        (yyval.node) = createNode(NODE_THIS, "this", lineNumber);
    ;}
    break;

  case 79:

/* Line 1464 of yacc.c  */
#line 496 "parser.y"
    {
        (yyval.node) = makeBinary("+", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 80:

/* Line 1464 of yacc.c  */
#line 500 "parser.y"
    {
        (yyval.node) = makeBinary("-", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 81:

/* Line 1464 of yacc.c  */
#line 504 "parser.y"
    {
        (yyval.node) = makeBinary("*", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 82:

/* Line 1464 of yacc.c  */
#line 508 "parser.y"
    {
        (yyval.node) = makeBinary("/", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 83:

/* Line 1464 of yacc.c  */
#line 512 "parser.y"
    {
        (yyval.node) = makeBinary("%", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 84:

/* Line 1464 of yacc.c  */
#line 516 "parser.y"
    {
        (yyval.node) = makeBinary("==", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 85:

/* Line 1464 of yacc.c  */
#line 520 "parser.y"
    {
        (yyval.node) = makeBinary("!=", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 86:

/* Line 1464 of yacc.c  */
#line 524 "parser.y"
    {
        (yyval.node) = makeBinary("<", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 87:

/* Line 1464 of yacc.c  */
#line 528 "parser.y"
    {
        (yyval.node) = makeBinary(">", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 88:

/* Line 1464 of yacc.c  */
#line 532 "parser.y"
    {
        (yyval.node) = makeBinary("<=", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 89:

/* Line 1464 of yacc.c  */
#line 536 "parser.y"
    {
        (yyval.node) = makeBinary(">=", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 90:

/* Line 1464 of yacc.c  */
#line 540 "parser.y"
    {
        (yyval.node) = makeBinary("&&", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 91:

/* Line 1464 of yacc.c  */
#line 544 "parser.y"
    {
        (yyval.node) = makeBinary("||", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;

  case 92:

/* Line 1464 of yacc.c  */
#line 548 "parser.y"
    {
        (yyval.node) = createNode(NODE_UNARY, "!", lineNumber);
        (yyval.node)->left = (yyvsp[(2) - (2)].node);
    ;}
    break;

  case 93:

/* Line 1464 of yacc.c  */
#line 553 "parser.y"
    {
        (yyval.node) = createNode(NODE_UNARY, "-", lineNumber);
        (yyval.node)->left = (yyvsp[(2) - (2)].node);
    ;}
    break;

  case 94:

/* Line 1464 of yacc.c  */
#line 558 "parser.y"
    {
        (yyval.node) = (yyvsp[(2) - (3)].node);
    ;}
    break;

  case 95:

/* Line 1464 of yacc.c  */
#line 564 "parser.y"
    {
        (yyval.node) = NULL;
    ;}
    break;

  case 96:

/* Line 1464 of yacc.c  */
#line 568 "parser.y"
    {
        (yyval.node) = (yyvsp[(1) - (1)].node);
    ;}
    break;

  case 97:

/* Line 1464 of yacc.c  */
#line 575 "parser.y"
    {
        (yyval.node) = (yyvsp[(1) - (1)].node);
    ;}
    break;

  case 98:

/* Line 1464 of yacc.c  */
#line 579 "parser.y"
    {
        (yyval.node) = appendNode((yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node));
    ;}
    break;



/* Line 1464 of yacc.c  */
#line 2483 "parser.tab.c"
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
#line 584 "parser.y"


void yyerror(const char *message) {
    fprintf(stderr, "Syntax Error at line %d: %s\n",
            lineNumber, message);
}

