
#ifndef AST_H
#define AST_H

typedef enum {
    NODE_PROGRAM,
    NODE_BLOCK,
    NODE_DECLARATION,
    NODE_ASSIGNMENT,

    NODE_NUMBER,
    NODE_CHAR,
    NODE_STRING,
    NODE_BOOLEAN,
    NODE_IDENTIFIER,

    NODE_BINARY,
    NODE_UNARY,
    NODE_ARRAY_ACCESS,

    NODE_PRINT,
    NODE_INPUT,

    NODE_IF,
    NODE_SWITCH,
    NODE_CASE,
    NODE_DEFAULT,

    NODE_WHILE,
    NODE_DO_WHILE,
    NODE_FOR,

    NODE_BREAK,
    NODE_CONTINUE,

    NODE_FUNCTION,
    NODE_PARAMETER,
    NODE_CALL,
    NODE_RETURN,

    NODE_CLASS,
    NODE_NEW,
    NODE_MEMBER_ACCESS,
    NODE_THIS,
    NODE_SUPER,

    NODE_EMPTY

} NodeType;


typedef struct ASTNode {

    NodeType type;

    char value[100];
    char dataType[20];

    struct ASTNode *left;
    struct ASTNode *right;
    struct ASTNode *third;

    struct ASTNode *condition;
    struct ASTNode *body;
    struct ASTNode *elseBody;

    struct ASTNode *init;
    struct ASTNode *update;

    struct ASTNode *parameters;
    struct ASTNode *arguments;

    int arraySize;
    int isArray;

    struct ASTNode *next;

    int line;

} ASTNode;


ASTNode* createNode(NodeType type, const char* value, int line);

void printAST(ASTNode* root);

void freeAST(ASTNode* root);

#endif
