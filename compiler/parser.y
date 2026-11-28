
%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

extern int lineNumber;

ASTNode *root = NULL;

int yylex(void);
void yyerror(const char *message);

static ASTNode *appendNode(ASTNode *list, ASTNode *node) {
    if (node == NULL) return list;
    if (list == NULL) return node;

    ASTNode *temp = list;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = node;
    return list;
}

static ASTNode *makeDeclaration(char *type, char *name,
                                ASTNode *initializer) {
    ASTNode *node = createNode(NODE_DECLARATION, type, lineNumber);
    node->left = createNode(NODE_IDENTIFIER, name, lineNumber);
    node->right = initializer;
    return node;
}

static ASTNode *makeAssignment(ASTNode *left, ASTNode *right) {
    ASTNode *node = createNode(NODE_ASSIGNMENT, "=", lineNumber);
    node->left = left;
    node->right = right;
    return node;
}

static ASTNode *makeIncrement(char *name, const char *op) {
    ASTNode *identifier =
        createNode(NODE_IDENTIFIER, name, lineNumber);

    ASTNode *binary =
        createNode(NODE_BINARY,
                   strcmp(op, "++") == 0 ? "+" : "-",
                   lineNumber);

    binary->left =
        createNode(NODE_IDENTIFIER, name, lineNumber);

    binary->right =
        createNode(NODE_NUMBER, "1", lineNumber);

    return makeAssignment(identifier, binary);
}
%}

%union {
    ASTNode *node;
    char *text;
}

%token INT FLOAT DOUBLE BOOL CHAR STRING VOID
%token IF ELSE WHILE DO FOR
%token PRINT INPUT
%token TRUE FALSE
%token SWITCH CASE DEFAULT
%token BREAK CONTINUE RETURN
%token CLASS PUBLIC PRIVATE STATIC
%token NEW THIS SUPER

%token PLUS MINUS MULTIPLY DIVIDE MODULO
%token EQ NE LE GE LT GT
%token AND OR NOT ASSIGN
%token INC DEC
%token DOT

%token SEMICOLON COMMA COLON
%token LPAREN RPAREN
%token LBRACE RBRACE
%token LBRACKET RBRACKET

%token <text> NUMBER_TOKEN
%token <text> IDENTIFIER_TOKEN
%token <text> CHAR_TOKEN
%token <text> STRING_TOKEN

%type <node> program statements statement
%type <node> declaration assignment
%type <node> print_statement input_statement
%type <node> if_statement while_statement do_while_statement
%type <node> for_statement for_init for_update optional_condition
%type <node> block expression
%type <node> switch_statement cases case_statement
%type <node> function_declaration parameters parameter
%type <node> arguments argument_list
%type <node> return_statement
%type <node> class_declaration
%type <node> type array_declaration
%type <node> optional_initializer

%nonassoc LOWER_THAN_ELSE
%nonassoc ELSE

%left OR
%left AND
%left EQ NE
%left LT GT LE GE
%left PLUS MINUS
%left MULTIPLY DIVIDE MODULO
%right NOT UMINUS
%left DOT
%left LPAREN

%start program

%%

program:
    statements
    {
        root = createNode(NODE_PROGRAM, "PROGRAM", lineNumber);
        root->body = $1;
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

statement:
      declaration          { $$ = $1; }
    | array_declaration    { $$ = $1; }
    | assignment           { $$ = $1; }
    | print_statement      { $$ = $1; }
    | input_statement      { $$ = $1; }
    | if_statement         { $$ = $1; }
    | while_statement      { $$ = $1; }
    | do_while_statement   { $$ = $1; }
    | for_statement        { $$ = $1; }
    | switch_statement     { $$ = $1; }
    | function_declaration { $$ = $1; }
    | return_statement     { $$ = $1; }
    | class_declaration    { $$ = $1; }
    | BREAK SEMICOLON
      {
          $$ = createNode(NODE_BREAK, "break", lineNumber);
      }
    | CONTINUE SEMICOLON
      {
          $$ = createNode(NODE_CONTINUE, "continue", lineNumber);
      }
    | block                { $$ = $1; }
    | SEMICOLON
      {
          $$ = createNode(NODE_EMPTY, "empty", lineNumber);
      }
    ;

type:
      INT
      {
          $$ = createNode(NODE_EMPTY, "int", lineNumber);
      }
    | FLOAT
      {
          $$ = createNode(NODE_EMPTY, "float", lineNumber);
      }
    | DOUBLE
      {
          $$ = createNode(NODE_EMPTY, "double", lineNumber);
      }
    | BOOL
      {
          $$ = createNode(NODE_EMPTY, "bool", lineNumber);
      }
    | CHAR
      {
          $$ = createNode(NODE_EMPTY, "char", lineNumber);
      }
    | STRING
      {
          $$ = createNode(NODE_EMPTY, "string", lineNumber);
      }
    | VOID
      {
          $$ = createNode(NODE_EMPTY, "void", lineNumber);
      }
    ;

optional_initializer:
      /* empty */ { $$ = NULL; }
    | ASSIGN expression { $$ = $2; }
    ;

declaration:
    type IDENTIFIER_TOKEN optional_initializer SEMICOLON
    {
        $$ = makeDeclaration($1->value, $2, $3);
        free($2);
        freeAST($1);
    }
    ;

array_declaration:
    type IDENTIFIER_TOKEN
    LBRACKET NUMBER_TOKEN RBRACKET SEMICOLON
    {
        $$ = makeDeclaration($1->value, $2, NULL);
        $$->isArray = 1;
        $$->arraySize = atoi($4);

        free($2);
        free($4);
        freeAST($1);
    }
    ;

assignment:
    expression ASSIGN expression SEMICOLON
    {
        $$ = makeAssignment($1, $3);
    }
    ;

for_init:
      /* empty */
      {
          $$ = NULL;
      }
    | type IDENTIFIER_TOKEN optional_initializer
      {
          $$ = makeDeclaration($1->value, $2, $3);
          free($2);
          freeAST($1);
      }
    | expression ASSIGN expression
      {
          $$ = makeAssignment($1, $3);
      }
    ;

for_update:
      /* empty */
      {
          $$ = NULL;
      }
    | expression ASSIGN expression
      {
          $$ = makeAssignment($1, $3);
      }
    | IDENTIFIER_TOKEN INC
      {
          $$ = makeIncrement($1, "++");
          free($1);
      }
    | IDENTIFIER_TOKEN DEC
      {
          $$ = makeIncrement($1, "--");
          free($1);
      }
    ;

optional_condition:
      /* empty */ { $$ = NULL; }
    | expression { $$ = $1; }
    ;

print_statement:
    PRINT LPAREN expression RPAREN SEMICOLON
    {
        $$ = createNode(NODE_PRINT, "print", lineNumber);
        $$->left = $3;
    }
    ;

input_statement:
    INPUT LPAREN expression RPAREN SEMICOLON
    {
        $$ = createNode(NODE_INPUT, "input", lineNumber);
        $$->left = $3;
    }
    ;

if_statement:
    IF LPAREN expression RPAREN statement %prec LOWER_THAN_ELSE
    {
        $$ = createNode(NODE_IF, "if", lineNumber);
        $$->condition = $3;
        $$->body = $5;
    }
    | IF LPAREN expression RPAREN statement ELSE statement
    {
        $$ = createNode(NODE_IF, "if-else", lineNumber);
        $$->condition = $3;
        $$->body = $5;
        $$->elseBody = $7;
    }
    ;

while_statement:
    WHILE LPAREN expression RPAREN statement
    {
        $$ = createNode(NODE_WHILE, "while", lineNumber);
        $$->condition = $3;
        $$->body = $5;
    }
    ;

do_while_statement:
    DO statement WHILE LPAREN expression RPAREN SEMICOLON
    {
        $$ = createNode(NODE_DO_WHILE, "do-while", lineNumber);
        $$->body = $2;
        $$->condition = $5;
    }
    ;

for_statement:
    FOR LPAREN for_init SEMICOLON
    optional_condition SEMICOLON for_update
    RPAREN statement
    {
        $$ = createNode(NODE_FOR, "for", lineNumber);
        $$->init = $3;
        $$->condition = $5;
        $$->update = $7;
        $$->body = $9;
    }
    ;

switch_statement:
    SWITCH LPAREN expression RPAREN
    LBRACE cases RBRACE
    {
        $$ = createNode(NODE_SWITCH, "switch", lineNumber);
        $$->condition = $3;
        $$->body = $6;
    }
    ;

cases:
      /* empty */ { $$ = NULL; }
    | cases case_statement
      {
          $$ = appendNode($1, $2);
      }
    ;

case_statement:
    CASE expression COLON statements
    {
        $$ = createNode(NODE_CASE, "case", lineNumber);
        $$->condition = $2;
        $$->body = $4;
    }
    | DEFAULT COLON statements
    {
        $$ = createNode(NODE_DEFAULT, "default", lineNumber);
        $$->body = $3;
    }
    ;

return_statement:
    RETURN SEMICOLON
    {
        $$ = createNode(NODE_RETURN, "return", lineNumber);
    }
    | RETURN expression SEMICOLON
    {
        $$ = createNode(NODE_RETURN, "return", lineNumber);
        $$->left = $2;
    }
    ;

function_declaration:
    type IDENTIFIER_TOKEN
    LPAREN parameters RPAREN block
    {
        $$ = createNode(NODE_FUNCTION, $2, lineNumber);
        snprintf($$->dataType, sizeof($$->dataType),
                 "%s", $1->value);
        $$->parameters = $4;
        $$->body = $6;

        free($2);
        freeAST($1);
    }
    ;

parameters:
      /* empty */ { $$ = NULL; }
    | parameter { $$ = $1; }
    | parameters COMMA parameter
      {
          $$ = appendNode($1, $3);
      }
    ;

parameter:
    type IDENTIFIER_TOKEN
    {
        $$ = createNode(NODE_PARAMETER, $1->value, lineNumber);
        $$->left = createNode(NODE_IDENTIFIER, $2, lineNumber);

        free($2);
        freeAST($1);
    }
    ;

class_declaration:
    CLASS IDENTIFIER_TOKEN block
    {
        $$ = createNode(NODE_CLASS, $2, lineNumber);
        $$->body = $3;
        free($2);
    }
    ;

block:
    LBRACE statements RBRACE
    {
        $$ = createNode(NODE_BLOCK, "block", lineNumber);
        $$->body = $2;
    }
    ;

arguments:
      /* empty */ { $$ = NULL; }
    | argument_list { $$ = $1; }
    ;

argument_list:
      expression { $$ = $1; }
    | argument_list COMMA expression
      {
          $$ = appendNode($1, $3);
      }
    ;

expression:
      NUMBER_TOKEN
      {
          $$ = createNode(NODE_NUMBER, $1, lineNumber);
          free($1);
      }
    | IDENTIFIER_TOKEN
      {
          $$ = createNode(NODE_IDENTIFIER, $1, lineNumber);
          free($1);
      }
    | CHAR_TOKEN
      {
          $$ = createNode(NODE_CHAR, $1, lineNumber);
          free($1);
      }
    | STRING_TOKEN
      {
          $$ = createNode(NODE_STRING, $1, lineNumber);
          free($1);
      }
    | TRUE
      {
          $$ = createNode(NODE_BOOLEAN, "true", lineNumber);
      }
    | FALSE
      {
          $$ = createNode(NODE_BOOLEAN, "false", lineNumber);
      }

    | expression PLUS expression
      {
          $$ = createNode(NODE_BINARY, "+", lineNumber);
          $$->left = $1; $$->right = $3;
      }
    | expression MINUS expression
      {
          $$ = createNode(NODE_BINARY, "-", lineNumber);
          $$->left = $1; $$->right = $3;
      }
    | expression MULTIPLY expression
      {
          $$ = createNode(NODE_BINARY, "*", lineNumber);
          $$->left = $1; $$->right = $3;
      }
    | expression DIVIDE expression
      {
          $$ = createNode(NODE_BINARY, "/", lineNumber);
          $$->left = $1; $$->right = $3;
      }
    | expression MODULO expression
      {
          $$ = createNode(NODE_BINARY, "%", lineNumber);
          $$->left = $1; $$->right = $3;
      }

    | expression EQ expression
      {
          $$ = createNode(NODE_BINARY, "==", lineNumber);
          $$->left = $1; $$->right = $3;
      }
    | expression NE expression
      {
          $$ = createNode(NODE_BINARY, "!=", lineNumber);
          $$->left = $1; $$->right = $3;
      }
    | expression LT expression
      {
          $$ = createNode(NODE_BINARY, "<", lineNumber);
          $$->left = $1; $$->right = $3;
      }
    | expression GT expression
      {
          $$ = createNode(NODE_BINARY, ">", lineNumber);
          $$->left = $1; $$->right = $3;
      }
    | expression LE expression
      {
          $$ = createNode(NODE_BINARY, "<=", lineNumber);
          $$->left = $1; $$->right = $3;
      }
    | expression GE expression
      {
          $$ = createNode(NODE_BINARY, ">=", lineNumber);
          $$->left = $1; $$->right = $3;
      }

    | expression AND expression
      {
          $$ = createNode(NODE_BINARY, "&&", lineNumber);
          $$->left = $1; $$->right = $3;
      }
    | expression OR expression
      {
          $$ = createNode(NODE_BINARY, "||", lineNumber);
          $$->left = $1; $$->right = $3;
      }

    | NOT expression
      {
          $$ = createNode(NODE_UNARY, "!", lineNumber);
          $$->left = $2;
      }
    | MINUS expression %prec UMINUS
      {
          $$ = createNode(NODE_UNARY, "-", lineNumber);
          $$->left = $2;
      }
    | IDENTIFIER_TOKEN INC
      {
          $$ = createNode(NODE_UNARY, "post++", lineNumber);
          $$->left = createNode(NODE_IDENTIFIER, $1, lineNumber);
          free($1);
      }
    | IDENTIFIER_TOKEN DEC
      {
          $$ = createNode(NODE_UNARY, "post--", lineNumber);
          $$->left = createNode(NODE_IDENTIFIER, $1, lineNumber);
          free($1);
      }

    | IDENTIFIER_TOKEN LBRACKET expression RBRACKET
      {
          $$ = createNode(NODE_ARRAY_ACCESS, "array", lineNumber);
          $$->left = createNode(NODE_IDENTIFIER, $1, lineNumber);
          $$->right = $3;
          free($1);
      }

    | IDENTIFIER_TOKEN LPAREN arguments RPAREN
      {
          $$ = createNode(NODE_CALL, $1, lineNumber);
          $$->arguments = $3;
          free($1);
      }

    | expression DOT IDENTIFIER_TOKEN
      {
          $$ = createNode(NODE_MEMBER_ACCESS, $3, lineNumber);
          $$->left = $1;
          free($3);
      }

    | NEW IDENTIFIER_TOKEN LPAREN arguments RPAREN
      {
          $$ = createNode(NODE_NEW, $2, lineNumber);
          $$->arguments = $4;
          free($2);
      }

    | THIS
      {
          $$ = createNode(NODE_THIS, "this", lineNumber);
      }
    | SUPER
      {
          $$ = createNode(NODE_SUPER, "super", lineNumber);
      }

    | LPAREN expression RPAREN
      {
          $$ = $2;
      }
    ;

%%

void yyerror(const char *message) {
    fprintf(stderr,
            "Syntax Error at line %d: %s\n",
            lineNumber, message);
}
