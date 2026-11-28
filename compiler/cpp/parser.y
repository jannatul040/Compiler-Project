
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
%}

%code requires {
    #include "../ast.h"
}

%error-verbose

%union {
    ASTNode *node;
    char *text;
}

%token INCLUDE USING NAMESPACE STD
%token COUT CIN ENDL OUTPUT_OP INPUT_OP

%token INT FLOAT DOUBLE BOOL CHAR STRING VOID
%token IF ELSE WHILE DO FOR
%token PRINT INPUT TRUE FALSE
%token BREAK CONTINUE RETURN
%token CLASS PUBLIC PRIVATE PROTECTED STATIC
%token NEW THIS

%token PLUS MINUS MULTIPLY DIVIDE MODULO
%token EQ NE LE GE LT GT
%token AND OR NOT ASSIGN
%token INC DEC DOT

%token SEMICOLON COMMA COLON
%token LPAREN RPAREN LBRACE RBRACE
%token LBRACKET RBRACKET

%token <text> NUMBER_TOKEN IDENTIFIER_TOKEN
%token <text> STRING_TOKEN CHAR_TOKEN

%type <node> program preprocessor
%type <node> statements statement block
%type <node> declaration array_declaration
%type <node> assignment print_statement input_statement
%type <node> output_statement output_items output_item
%type <node> input_items
%type <node> if_statement while_statement do_statement for_statement
%type <node> function_declaration class_declaration
%type <node> parameters parameter parameter_list
%type <node> arguments argument_list
%type <node> expression
%type <node> for_init for_update
%type <text> type

%left OR
%left AND
%left EQ NE
%left LT GT LE GE
%left PLUS MINUS
%left MULTIPLY DIVIDE MODULO
%right NOT
%right UMINUS
%left DOT
%left LBRACKET RBRACKET
%left LPAREN RPAREN

%nonassoc LOWER_THAN_ELSE
%nonassoc ELSE

%start program

%%

program:
    preprocessor statements
    {
        root = createNode(NODE_PROGRAM, "Program", lineNumber);
        root->body = $2;
    }
;

preprocessor:
    {
        $$ = NULL;
    }
    | preprocessor INCLUDE
    {
        $$ = $1;
    }
    | preprocessor USING NAMESPACE STD SEMICOLON
    {
        $$ = $1;
    }
;

statements:
    {
        $$ = NULL;
    }
    | statements statement
    {
        $$ = appendNode($1, $2);
    }
;

statement:
    declaration
    | array_declaration
    | assignment SEMICOLON
    | print_statement
    | input_statement
    | output_statement
    | if_statement
    | while_statement
    | do_statement
    | for_statement
    | function_declaration
    | class_declaration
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
    | block
    | SEMICOLON
    {
        $$ = createNode(NODE_EMPTY, "", lineNumber);
    }
;

block:
    LBRACE statements RBRACE
    {
        $$ = createNode(NODE_BLOCK, "Block", lineNumber);
        $$->body = $2;
    }
;

type:
    INT     { $$ = "int"; }
    | FLOAT { $$ = "float"; }
    | DOUBLE { $$ = "double"; }
    | BOOL  { $$ = "bool"; }
    | CHAR  { $$ = "char"; }
    | STRING { $$ = "string"; }
    | VOID  { $$ = "void"; }
;

declaration:
    type IDENTIFIER_TOKEN SEMICOLON
    {
        ASTNode *id = createNode(NODE_IDENTIFIER, $2, lineNumber);
        $$ = makeDeclaration($1, id, NULL);
    }
    | type IDENTIFIER_TOKEN ASSIGN expression SEMICOLON
    {
        ASTNode *id = createNode(NODE_IDENTIFIER, $2, lineNumber);
        $$ = makeDeclaration($1, id, $4);
    }
;

array_declaration:
    type IDENTIFIER_TOKEN LBRACKET NUMBER_TOKEN RBRACKET SEMICOLON
    {
        ASTNode *id = createNode(NODE_IDENTIFIER, $2, lineNumber);
        $$ = makeDeclaration($1, id, NULL);
        $$->isArray = 1;
        $$->arraySize = atoi($4);
    }
;

assignment:
    IDENTIFIER_TOKEN ASSIGN expression
    {
        ASTNode *id = createNode(NODE_IDENTIFIER, $1, lineNumber);
        $$ = makeAssignment(id, $3);
    }
    | IDENTIFIER_TOKEN INC
    {
        ASTNode *id = createNode(NODE_IDENTIFIER, $1, lineNumber);
        ASTNode *one = createNode(NODE_NUMBER, "1", lineNumber);
        ASTNode *sum = makeBinary("+", id, one);

        $$ = makeAssignment(
            createNode(NODE_IDENTIFIER, $1, lineNumber), sum
        );
    }
    | IDENTIFIER_TOKEN DEC
    {
        ASTNode *id = createNode(NODE_IDENTIFIER, $1, lineNumber);
        ASTNode *one = createNode(NODE_NUMBER, "1", lineNumber);
        ASTNode *difference = makeBinary("-", id, one);

        $$ = makeAssignment(
            createNode(NODE_IDENTIFIER, $1, lineNumber), difference
        );
    }
;

print_statement:
    PRINT LPAREN expression RPAREN SEMICOLON
    {
        $$ = makePrint($3);
    }
;

/* C++ output: cout << expression << expression; */

output_statement:
    COUT OUTPUT_OP output_items SEMICOLON
    {
        $$ = $3;
    }
;

output_items:
    output_item
    {
        $$ = makePrint($1);
    }
    | output_items OUTPUT_OP output_item
    {
        $$ = appendNode($1, makePrint($3));
    }
;

output_item:
    expression
    {
        $$ = $1;
    }
    | ENDL
    {
        $$ = createNode(NODE_STRING, "\"\\n\"", lineNumber);
    }
;

/* C++ input: cin >> variable; */

input_statement:
    INPUT LPAREN IDENTIFIER_TOKEN RPAREN SEMICOLON
    {
        $$ = makeInput($3);
    }
    | CIN INPUT_OP input_items SEMICOLON
    {
        $$ = $3;
    }
;

input_items:
    IDENTIFIER_TOKEN
    {
        $$ = makeInput($1);
    }
    | input_items INPUT_OP IDENTIFIER_TOKEN
    {
        $$ = appendNode($1, makeInput($3));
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

do_statement:
    DO statement WHILE LPAREN expression RPAREN SEMICOLON
    {
        $$ = createNode(NODE_DO_WHILE, "do-while", lineNumber);
        $$->body = $2;
        $$->condition = $5;
    }
;

for_statement:
    FOR LPAREN for_init SEMICOLON expression SEMICOLON for_update RPAREN statement
    {
        $$ = createNode(NODE_FOR, "for", lineNumber);
        $$->init = $3;
        $$->condition = $5;
        $$->update = $7;
        $$->body = $9;
    }
;

for_init:
    {
        $$ = NULL;
    }
    | type IDENTIFIER_TOKEN
    {
        ASTNode *id = createNode(NODE_IDENTIFIER, $2, lineNumber);
        $$ = makeDeclaration($1, id, NULL);
    }
    | type IDENTIFIER_TOKEN ASSIGN expression
    {
        ASTNode *id = createNode(NODE_IDENTIFIER, $2, lineNumber);
        $$ = makeDeclaration($1, id, $4);
    }
    | assignment
;

for_update:
    {
        $$ = NULL;
    }
    | assignment
;

function_declaration:
    type IDENTIFIER_TOKEN LPAREN parameters RPAREN block
    {
        $$ = createNode(NODE_FUNCTION, $2, lineNumber);
        strcpy($$->dataType, $1);
        $$->parameters = $4;
        $$->body = $6;
    }
;

parameters:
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
    type IDENTIFIER_TOKEN
    {
        $$ = createNode(NODE_PARAMETER, $1, lineNumber);
        $$->left = createNode(NODE_IDENTIFIER, $2, lineNumber);
    }
;

class_declaration:
    CLASS IDENTIFIER_TOKEN block
    {
        $$ = createNode(NODE_CLASS, $2, lineNumber);
        $$->body = $3;
    }
;

expression:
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
    | IDENTIFIER_TOKEN LPAREN arguments RPAREN
    {
        $$ = createNode(NODE_CALL, $1, lineNumber);
        $$->arguments = $3;
    }
    | IDENTIFIER_TOKEN LBRACKET expression RBRACKET
    {
        $$ = createNode(NODE_ARRAY_ACCESS, $1, lineNumber);
        $$->left = $3;
    }
    | expression DOT IDENTIFIER_TOKEN
    {
        $$ = createNode(NODE_MEMBER_ACCESS, $3, lineNumber);
        $$->left = $1;
    }
    | NEW IDENTIFIER_TOKEN LPAREN arguments RPAREN
    {
        $$ = createNode(NODE_NEW, $2, lineNumber);
        $$->arguments = $4;
    }
    | THIS
    {
        $$ = createNode(NODE_THIS, "this", lineNumber);
    }
    | expression PLUS expression
    {
        $$ = makeBinary("+", $1, $3);
    }
    | expression MINUS expression
    {
        $$ = makeBinary("-", $1, $3);
    }
    | expression MULTIPLY expression
    {
        $$ = makeBinary("*", $1, $3);
    }
    | expression DIVIDE expression
    {
        $$ = makeBinary("/", $1, $3);
    }
    | expression MODULO expression
    {
        $$ = makeBinary("%", $1, $3);
    }
    | expression EQ expression
    {
        $$ = makeBinary("==", $1, $3);
    }
    | expression NE expression
    {
        $$ = makeBinary("!=", $1, $3);
    }
    | expression LT expression
    {
        $$ = makeBinary("<", $1, $3);
    }
    | expression GT expression
    {
        $$ = makeBinary(">", $1, $3);
    }
    | expression LE expression
    {
        $$ = makeBinary("<=", $1, $3);
    }
    | expression GE expression
    {
        $$ = makeBinary(">=", $1, $3);
    }
    | expression AND expression
    {
        $$ = makeBinary("&&", $1, $3);
    }
    | expression OR expression
    {
        $$ = makeBinary("||", $1, $3);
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
    | LPAREN expression RPAREN
    {
        $$ = $2;
    }
;

arguments:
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

void yyerror(const char *message) {
    fprintf(stderr, "Syntax Error at line %d: %s\n",
            lineNumber, message);
}
