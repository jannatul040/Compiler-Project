
%{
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
%}

%code requires {
    #include "../ast.h"
}

%union {
    ASTNode *node;
    char *text;
}

%token INT FLOAT DOUBLE BOOL CHAR STRING VOID
%token IF ELSE WHILE DO FOR
%token TRUE FALSE
%token BREAK CONTINUE RETURN
%token CLASS PUBLIC PRIVATE PROTECTED STATIC
%token NEW THIS
%token SYSTEM OUT PRINTLN PRINT

%token PLUS MINUS MULTIPLY DIVIDE MODULO
%token EQ NE LE GE LT GT
%token AND OR NOT ASSIGN
%token INC DEC DOT

%token SEMICOLON COMMA COLON
%token LPAREN RPAREN LBRACE RBRACE
%token LBRACKET RBRACKET

%token <text> NUMBER_TOKEN
%token <text> IDENTIFIER_TOKEN
%token <text> STRING_TOKEN
%token <text> CHAR_TOKEN

%type <node> program
%type <node> class_declarations class_declaration
%type <node> class_members class_member
%type <node> statements statement block
%type <node> declaration array_declaration assignment
%type <node> print_statement
%type <node> if_statement while_statement do_statement for_statement
%type <node> parameters parameter parameter_list
%type <node> expression logical_or logical_and equality
%type <node> relational additive multiplicative unary postfix primary
%type <node> arguments argument_list
%type <node> for_init for_update optional_expression

%type <text> type array_suffix

%nonassoc LOWER_THAN_ELSE
%nonassoc ELSE

%start program

%%

/* ================= PROGRAM ================= */

program:
    class_declarations
    {
        root = createNode(NODE_PROGRAM, "Java Program", lineNumber);
        root->body = $1;
        $$ = root;
    }
;

class_declarations:
    class_declaration
    {
        $$ = $1;
    }
    | class_declarations class_declaration
    {
        $$ = appendNode($1, $2);
    }
;

/* ================= MODIFIERS ================= */

modifier_list:
      modifier
    | modifier_list modifier
;

modifier:
      PUBLIC
    | PRIVATE
    | PROTECTED
    | STATIC
;

/* ================= TYPES ================= */

type:
      INT    { $$ = "int"; }
    | FLOAT  { $$ = "float"; }
    | DOUBLE { $$ = "double"; }
    | BOOL   { $$ = "bool"; }
    | CHAR   { $$ = "char"; }
    | STRING { $$ = "string"; }
    | VOID   { $$ = "void"; }
;

array_suffix:
      /* empty */
      {
          $$ = "";
      }
    | LBRACKET RBRACKET
      {
          $$ = "[]";
      }
;

/* ================= CLASSES ================= */

class_declaration:
    modifier_list CLASS IDENTIFIER_TOKEN
    LBRACE class_members RBRACE
    {
        $$ = createNode(NODE_CLASS, $3, lineNumber);
        $$->body = $5;
    }

    | CLASS IDENTIFIER_TOKEN
      LBRACE class_members RBRACE
    {
        $$ = createNode(NODE_CLASS, $2, lineNumber);
        $$->body = $4;
    }
;

class_members:
      /* empty */
      {
          $$ = NULL;
      }
    | class_members class_member
      {
          $$ = appendNode($1, $2);
      }
;

/* ================= CLASS MEMBERS ================= */

class_member:

    /* Field declaration */
    type IDENTIFIER_TOKEN SEMICOLON
    {
        ASTNode *id =
            createNode(NODE_IDENTIFIER, $2, lineNumber);

        $$ = makeDeclaration($1, id, NULL);
    }

    /* Initialized field declaration */
    | type IDENTIFIER_TOKEN ASSIGN expression SEMICOLON
    {
        ASTNode *id =
            createNode(NODE_IDENTIFIER, $2, lineNumber);

        $$ = makeDeclaration($1, id, $4);
    }

    /* Array field declaration */
    | type IDENTIFIER_TOKEN
      LBRACKET NUMBER_TOKEN RBRACKET SEMICOLON
    {
        ASTNode *id =
            createNode(NODE_IDENTIFIER, $2, lineNumber);

        $$ = makeDeclaration($1, id, NULL);
        $$->isArray = 1;
        $$->arraySize = atoi($4);
    }

    /* Method without modifiers */
    | type IDENTIFIER_TOKEN
      LPAREN parameters RPAREN block
    {
        $$ = createNode(NODE_FUNCTION, $2, lineNumber);
        strcpy($$->dataType, $1);
        $$->parameters = $4;
        $$->body = $6;
    }

    /* Method with modifiers */
    | modifier_list type IDENTIFIER_TOKEN
      LPAREN parameters RPAREN block
    {
        $$ = createNode(NODE_FUNCTION, $3, lineNumber);
        strcpy($$->dataType, $2);
        $$->parameters = $5;
        $$->body = $7;
    }
;

/* ================= PARAMETERS ================= */

parameters:
      /* empty */
      {
          $$ = NULL;
      }
    | parameter_list
      {
          $$ = $1;
      }
;

parameter_list:
    parameter
    {
        $$ = $1;
    }
    | parameter_list COMMA parameter
    {
        $$ = appendNode($1, $3);
    }
;

parameter:
    type array_suffix IDENTIFIER_TOKEN
    {
        $$ = createNode(NODE_PARAMETER, $1, lineNumber);

        if (strcmp($2, "[]") == 0) {
            $$->isArray = 1;

            snprintf($$->value, sizeof($$->value),
                     "%s[]", $1);
        }

        $$->left =
            createNode(NODE_IDENTIFIER, $3, lineNumber);
    }
;

/* ================= BLOCKS ================= */

block:
    LBRACE statements RBRACE
    {
        $$ = createNode(NODE_BLOCK, "Block", lineNumber);
        $$->body = $2;
    }
;

statements:
      /* empty */
      {
          $$ = NULL;
      }
    | statements statement
      {
          $$ = appendNode($1, $2);
      }
;

/* ================= STATEMENTS ================= */

statement:
      declaration
    | array_declaration
    | assignment SEMICOLON
    | print_statement
    | if_statement
    | while_statement
    | do_statement
    | for_statement
    | block

    | RETURN expression SEMICOLON
      {
          $$ = createNode(NODE_RETURN, "return", lineNumber);
          $$->left = $2;
      }

    | RETURN SEMICOLON
      {
          $$ = createNode(NODE_RETURN, "return", lineNumber);
      }

    | BREAK SEMICOLON
      {
          $$ = createNode(NODE_BREAK, "break", lineNumber);
      }

    | CONTINUE SEMICOLON
      {
          $$ = createNode(NODE_CONTINUE, "continue", lineNumber);
      }

    | SEMICOLON
      {
          $$ = createNode(NODE_EMPTY, "", lineNumber);
      }
;

/* ================= DECLARATIONS ================= */

declaration:
    type IDENTIFIER_TOKEN SEMICOLON
    {
        ASTNode *id =
            createNode(NODE_IDENTIFIER, $2, lineNumber);

        $$ = makeDeclaration($1, id, NULL);
    }

    | type IDENTIFIER_TOKEN ASSIGN expression SEMICOLON
    {
        ASTNode *id =
            createNode(NODE_IDENTIFIER, $2, lineNumber);

        $$ = makeDeclaration($1, id, $4);
    }
;

array_declaration:
    type IDENTIFIER_TOKEN
    LBRACKET NUMBER_TOKEN RBRACKET SEMICOLON
    {
        ASTNode *id =
            createNode(NODE_IDENTIFIER, $2, lineNumber);

        $$ = makeDeclaration($1, id, NULL);
        $$->isArray = 1;
        $$->arraySize = atoi($4);
    }
;

/* ================= ASSIGNMENTS ================= */

assignment:
    IDENTIFIER_TOKEN ASSIGN expression
    {
        ASTNode *id =
            createNode(NODE_IDENTIFIER, $1, lineNumber);

        $$ = makeAssignment(id, $3);
    }

    | IDENTIFIER_TOKEN INC
    {
        ASTNode *id1 =
            createNode(NODE_IDENTIFIER, $1, lineNumber);

        ASTNode *id2 =
            createNode(NODE_IDENTIFIER, $1, lineNumber);

        ASTNode *one =
            createNode(NODE_NUMBER, "1", lineNumber);

        $$ = makeAssignment(id1, makeBinary("+", id2, one));
    }

    | IDENTIFIER_TOKEN DEC
    {
        ASTNode *id1 =
            createNode(NODE_IDENTIFIER, $1, lineNumber);

        ASTNode *id2 =
            createNode(NODE_IDENTIFIER, $1, lineNumber);

        ASTNode *one =
            createNode(NODE_NUMBER, "1", lineNumber);

        $$ = makeAssignment(id1, makeBinary("-", id2, one));
    }
;

/* ================= PRINT ================= */

print_statement:
    SYSTEM DOT OUT DOT PRINTLN
    LPAREN optional_expression RPAREN SEMICOLON
    {
        $$ = createNode(NODE_PRINT, "println", lineNumber);
        $$->left = $7;
    }

    | SYSTEM DOT OUT DOT PRINT
    LPAREN optional_expression RPAREN SEMICOLON
    {
        $$ = createNode(NODE_PRINT, "print", lineNumber);
        $$->left = $7;
    }
;

optional_expression:
      /* empty */
      {
          $$ = NULL;
      }
    | expression
      {
          $$ = $1;
      }
;

/* ================= CONDITIONAL ================= */

if_statement:
    IF LPAREN expression RPAREN statement
    %prec LOWER_THAN_ELSE
    {
        $$ = createNode(NODE_IF, "if", lineNumber);
        $$->condition = $3;
        $$->body = $5;
    }

    | IF LPAREN expression RPAREN statement
      ELSE statement
    {
        $$ = createNode(NODE_IF, "if-else", lineNumber);
        $$->condition = $3;
        $$->body = $5;
        $$->elseBody = $7;
    }
;

/* ================= WHILE ================= */

while_statement:
    WHILE LPAREN expression RPAREN statement
    {
        $$ = createNode(NODE_WHILE, "while", lineNumber);
        $$->condition = $3;
        $$->body = $5;
    }
;

/* ================= DO WHILE ================= */

do_statement:
    DO statement WHILE LPAREN expression RPAREN SEMICOLON
    {
        $$ = createNode(NODE_DO_WHILE, "do-while", lineNumber);
        $$->body = $2;
        $$->condition = $5;
    }
;

/* ================= FOR ================= */

for_statement:
    FOR LPAREN for_init SEMICOLON
    optional_expression SEMICOLON
    for_update RPAREN statement
    {
        $$ = createNode(NODE_FOR, "for", lineNumber);
        $$->init = $3;
        $$->condition = $5;
        $$->update = $7;
        $$->body = $9;
    }
;

for_init:
      /* empty */
      {
          $$ = NULL;
      }

    | type IDENTIFIER_TOKEN
      {
          ASTNode *id =
              createNode(NODE_IDENTIFIER, $2, lineNumber);

          $$ = makeDeclaration($1, id, NULL);
      }

    | type IDENTIFIER_TOKEN ASSIGN expression
      {
          ASTNode *id =
              createNode(NODE_IDENTIFIER, $2, lineNumber);

          $$ = makeDeclaration($1, id, $4);
      }

    | assignment
;

for_update:
      /* empty */
      {
          $$ = NULL;
      }
    | assignment
      {
          $$ = $1;
      }
;

/* ================= EXPRESSIONS ================= */

expression:
    logical_or
    {
        $$ = $1;
    }
;

logical_or:
    logical_and
    {
        $$ = $1;
    }
    | logical_or OR logical_and
    {
        $$ = makeBinary("||", $1, $3);
    }
;

logical_and:
    equality
    {
        $$ = $1;
    }
    | logical_and AND equality
    {
        $$ = makeBinary("&&", $1, $3);
    }
;

equality:
    relational
    {
        $$ = $1;
    }
    | equality EQ relational
    {
        $$ = makeBinary("==", $1, $3);
    }
    | equality NE relational
    {
        $$ = makeBinary("!=", $1, $3);
    }
;

relational:
    additive
    {
        $$ = $1;
    }
    | relational LT additive
    {
        $$ = makeBinary("<", $1, $3);
    }
    | relational GT additive
    {
        $$ = makeBinary(">", $1, $3);
    }
    | relational LE additive
    {
        $$ = makeBinary("<=", $1, $3);
    }
    | relational GE additive
    {
        $$ = makeBinary(">=", $1, $3);
    }
;

additive:
    multiplicative
    {
        $$ = $1;
    }
    | additive PLUS multiplicative
    {
        $$ = makeBinary("+", $1, $3);
    }
    | additive MINUS multiplicative
    {
        $$ = makeBinary("-", $1, $3);
    }
;

multiplicative:
    unary
    {
        $$ = $1;
    }
    | multiplicative MULTIPLY unary
    {
        $$ = makeBinary("*", $1, $3);
    }
    | multiplicative DIVIDE unary
    {
        $$ = makeBinary("/", $1, $3);
    }
    | multiplicative MODULO unary
    {
        $$ = makeBinary("%", $1, $3);
    }
;

unary:
    postfix
    {
        $$ = $1;
    }
    | NOT unary
    {
        $$ = createNode(NODE_UNARY, "!", lineNumber);
        $$->left = $2;
    }
    | MINUS unary
    {
        $$ = createNode(NODE_UNARY, "-", lineNumber);
        $$->left = $2;
    }
;

/* ================= POSTFIX ================= */

postfix:
    primary
    {
        $$ = $1;
    }

    | IDENTIFIER_TOKEN LBRACKET expression RBRACKET
    {
        $$ = createNode(NODE_ARRAY_ACCESS, $1, lineNumber);

        $$->left =
            createNode(NODE_IDENTIFIER, $1, lineNumber);

        $$->right = $3;
    }

    | IDENTIFIER_TOKEN LPAREN arguments RPAREN
    {
        $$ = createNode(NODE_CALL, $1, lineNumber);
        $$->arguments = $3;
    }
;

/* ================= PRIMARY EXPRESSIONS ================= */

primary:
    NUMBER_TOKEN
    {
        $$ = createNode(NODE_NUMBER, $1, lineNumber);
    }

    | STRING_TOKEN
    {
        $$ = createNode(NODE_STRING, $1, lineNumber);
    }

    | CHAR_TOKEN
    {
        $$ = createNode(NODE_CHAR, $1, lineNumber);
    }

    | TRUE
    {
        $$ = createNode(NODE_BOOLEAN, "true", lineNumber);
    }

    | FALSE
    {
        $$ = createNode(NODE_BOOLEAN, "false", lineNumber);
    }

    | IDENTIFIER_TOKEN
    {
        $$ = createNode(NODE_IDENTIFIER, $1, lineNumber);
    }

    | LPAREN expression RPAREN
    {
        $$ = $2;
    }
;

/* ================= FUNCTION ARGUMENTS ================= */

arguments:
      /* empty */
      {
          $$ = NULL;
      }
    | argument_list
      {
          $$ = $1;
      }
;

argument_list:
    expression
    {
        $$ = $1;
    }
    | argument_list COMMA expression
    {
        $$ = appendNode($1, $3);
    }
;

%%

void yyerror(const char *message)
{
    fprintf(stderr,
            "Syntax Error at line %d: %s\n",
            lineNumber,
            message);
}
