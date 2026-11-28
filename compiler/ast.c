
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

// Create a new AST node
ASTNode* createNode(NodeType type, const char* value, int line) {
    ASTNode* newNode = (ASTNode*)calloc(1, sizeof(ASTNode));

    if (newNode == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    newNode->type = type;

    if (value != NULL) {
        strncpy(newNode->value, value, sizeof(newNode->value) - 1);
        newNode->value[sizeof(newNode->value) - 1] = '\0';
    }

    newNode->dataType[0] = '\0';
    newNode->line = line;
    newNode->arraySize = 0;
    newNode->isArray = 0;

    return newNode;
}

// Get readable name of AST node
const char* getNodeTypeName(NodeType type) {
    switch (type) {
        case NODE_PROGRAM:       return "PROGRAM";
        case NODE_BLOCK:         return "BLOCK";
        case NODE_DECLARATION:   return "DECLARATION";
        case NODE_ASSIGNMENT:    return "ASSIGNMENT";

        case NODE_NUMBER:        return "NUMBER";
        case NODE_CHAR:          return "CHAR";
        case NODE_STRING:        return "STRING";
        case NODE_BOOLEAN:       return "BOOLEAN";
        case NODE_IDENTIFIER:    return "IDENTIFIER";
        case NODE_BINARY:        return "BINARY";
        case NODE_UNARY:         return "UNARY";
        case NODE_ARRAY_ACCESS:  return "ARRAY ACCESS";

        case NODE_PRINT:         return "PRINT";
        case NODE_INPUT:         return "INPUT";

        case NODE_IF:            return "IF";
        case NODE_SWITCH:        return "SWITCH";
        case NODE_CASE:          return "CASE";
        case NODE_DEFAULT:       return "DEFAULT";

        case NODE_WHILE:         return "WHILE";
        case NODE_DO_WHILE:      return "DO WHILE";
        case NODE_FOR:           return "FOR";

        case NODE_BREAK:         return "BREAK";
        case NODE_CONTINUE:      return "CONTINUE";

        case NODE_FUNCTION:      return "FUNCTION";
        case NODE_PARAMETER:     return "PARAMETER";
        case NODE_CALL:          return "FUNCTION CALL";
        case NODE_RETURN:        return "RETURN";

        case NODE_CLASS:         return "CLASS";
        case NODE_NEW:           return "NEW";
        case NODE_MEMBER_ACCESS: return "MEMBER ACCESS";
        case NODE_THIS:          return "THIS";
        case NODE_SUPER:         return "SUPER";

        case NODE_EMPTY:         return "EMPTY";

        default:                 return "UNKNOWN";
    }
}

// Print AST recursively
void printAST(ASTNode* root) {
    if (root == NULL) {
        return;
    }

    printf("%s", getNodeTypeName(root->type));

    if (root->value[0] != '\0') {
        printf(" (%s)", root->value);
    }

    if (root->dataType[0] != '\0') {
        printf(" [Type: %s]", root->dataType);
    }

    printf(" [Line: %d]\n", root->line);

    if (root->init != NULL) {
        printf("  Initialization:\n");
        printAST(root->init);
    }

    if (root->condition != NULL) {
        printf("  Condition:\n");
        printAST(root->condition);
    }

    if (root->update != NULL) {
        printf("  Update:\n");
        printAST(root->update);
    }

    if (root->left != NULL) {
        printf("  Left:\n");
        printAST(root->left);
    }

    if (root->right != NULL) {
        printf("  Right:\n");
        printAST(root->right);
    }

    if (root->third != NULL) {
        printf("  Third:\n");
        printAST(root->third);
    }

    if (root->parameters != NULL) {
        printf("  Parameters:\n");
        printAST(root->parameters);
    }

    if (root->arguments != NULL) {
        printf("  Arguments:\n");
        printAST(root->arguments);
    }

    if (root->body != NULL) {
        printf("  Body:\n");
        printAST(root->body);
    }

    if (root->elseBody != NULL) {
        printf("  Else Branch:\n");
        printAST(root->elseBody);
    }

    if (root->next != NULL) {
        printf("  Next:\n");
        printAST(root->next);
    }
}

// Free AST memory
void freeAST(ASTNode* root) {
    if (root == NULL) {
        return;
    }

    freeAST(root->left);
    freeAST(root->right);
    freeAST(root->third);

    freeAST(root->condition);
    freeAST(root->body);
    freeAST(root->elseBody);

    freeAST(root->init);
    freeAST(root->update);

    freeAST(root->parameters);
    freeAST(root->arguments);

    freeAST(root->next);

    free(root);
}
