
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "semantic.h"

static int semanticErrors = 0;
static int loopDepth = 0;
static int breakableDepth = 0;

static void reportError(int line, const char *message) {
    semanticErrors++;
    printf("Semantic Error at line %d: %s\n", line, message);
}

static int isNumericType(const char *type) {
    return type != NULL &&
        (strcmp(type, "int") == 0 ||
         strcmp(type, "float") == 0 ||
         strcmp(type, "double") == 0);
}

static int isUnknown(const char *type) {
    return type == NULL || strcmp(type, "unknown") == 0;
}

int areTypesCompatible(const char *targetType,
                       const char *sourceType) {
    if (isUnknown(targetType) || isUnknown(sourceType))
        return 1;

    if (strcmp(targetType, sourceType) == 0)
        return 1;

    // Allow widening numeric conversions.
    if (strcmp(targetType, "double") == 0 &&
        (strcmp(sourceType, "float") == 0 ||
         strcmp(sourceType, "int") == 0))
        return 1;

    if (strcmp(targetType, "float") == 0 &&
        strcmp(sourceType, "int") == 0)
        return 1;

    return 0;
}

void initializeSemanticAnalysis(void) {
    semanticErrors = 0;
    loopDepth = 0;
    breakableDepth = 0;
    initializeSymbolTable();
}

int getSemanticErrorCount(void) {
    return semanticErrors;
}


// Determine expression type
const char* getExpressionType(ASTNode *node) {
    if (node == NULL)
        return "unknown";

    switch (node->type) {

        case NODE_NUMBER:
            if (strchr(node->value, '.') != NULL)
                return "float";
            return "int";

        case NODE_BOOLEAN:
            return "bool";

        case NODE_CHAR:
            return "char";

        case NODE_STRING:
            return "string";

        case NODE_IDENTIFIER: {
            Symbol *symbol =
                findSymbol(node->value, getCurrentScope());

            if (symbol == NULL) {
                char message[200];
                snprintf(message, sizeof(message),
                         "Undeclared variable '%s'", node->value);
                reportError(node->line, message);
                return "unknown";
            }

            return symbol->type;
        }

        case NODE_ARRAY_ACCESS:
            checkArrayAccess(node);

            if (node->left != NULL) {
                Symbol *symbol =
                    findSymbol(node->left->value, getCurrentScope());

                if (symbol != NULL)
                    return symbol->type;
            }
            return "unknown";

        case NODE_CALL:
            checkFunctionCall(node);

            if (node->value[0] != '\0') {
                Symbol *function = findFunction(node->value);

                if (function != NULL)
                    return function->returnType;
            }
            return "unknown";

        case NODE_NEW:
            return node->dataType[0] ?
                   node->dataType : node->value;

        case NODE_UNARY: {
            const char *operandType =
                getExpressionType(node->left);

            if (strcmp(node->value, "!") == 0) {
                if (strcmp(operandType, "bool") != 0 &&
                    !isNumericType(operandType) &&
                    !isUnknown(operandType)) {
                    reportError(node->line,
                        "Logical NOT requires a boolean or numeric expression");
                }
                return "bool";
            }

            if (strcmp(node->value, "++") == 0 ||
                strcmp(node->value, "--") == 0) {
                if (!isNumericType(operandType) &&
                    !isUnknown(operandType)) {
                    reportError(node->line,
                        "Increment and decrement require a numeric operand");
                }
                return operandType;
            }

            if (!isNumericType(operandType) &&
                !isUnknown(operandType)) {
                reportError(node->line,
                    "Unary arithmetic operator requires a numeric operand");
                return "unknown";
            }

            return operandType;
        }

        case NODE_BINARY: {
            const char *leftType =
                getExpressionType(node->left);

            const char *rightType =
                getExpressionType(node->right);

            const char *op = node->value;

            if (strcmp(op, "+") == 0 ||
                strcmp(op, "-") == 0 ||
                strcmp(op, "*") == 0 ||
                strcmp(op, "/") == 0 ||
                strcmp(op, "%") == 0) {

                if (!isNumericType(leftType) ||
                    !isNumericType(rightType)) {
                    if (!isUnknown(leftType) &&
                        !isUnknown(rightType)) {
                        reportError(node->line,
                            "Arithmetic operators require numeric operands");
                    }
                    return "unknown";
                }

                if (strcmp(leftType, "double") == 0 ||
                    strcmp(rightType, "double") == 0)
                    return "double";

                if (strcmp(leftType, "float") == 0 ||
                    strcmp(rightType, "float") == 0)
                    return "float";

                return "int";
            }

            if (strcmp(op, "==") == 0 ||
                strcmp(op, "!=") == 0 ||
                strcmp(op, "<") == 0 ||
                strcmp(op, ">") == 0 ||
                strcmp(op, "<=") == 0 ||
                strcmp(op, ">=") == 0) {

                if (!(isNumericType(leftType) &&
                      isNumericType(rightType)) &&
                    !areTypesCompatible(leftType, rightType)) {
                    if (!isUnknown(leftType) &&
                        !isUnknown(rightType)) {
                        reportError(node->line,
                            "Incompatible types in comparison");
                    }
                }

                return "bool";
            }

            if (strcmp(op, "&&") == 0 ||
                strcmp(op, "||") == 0) {

                if ((strcmp(leftType, "bool") != 0 &&
                     !isNumericType(leftType)) ||
                    (strcmp(rightType, "bool") != 0 &&
                     !isNumericType(rightType))) {
                    if (!isUnknown(leftType) &&
                        !isUnknown(rightType)) {
                        reportError(node->line,
                            "Logical operators require boolean or numeric operands");
                    }
                }

                return "bool";
            }

            return "unknown";
        }

        default:
            return "unknown";
    }
}


// Declaration checking
void checkDeclaration(ASTNode *node) {
    if (node == NULL || node->left == NULL)
        return;

    int success;

    if (node->isArray) {
        success = addArraySymbol(
            node->left->value,
            node->value,
            node->arraySize,
            getCurrentScope(),
            node->line
        );
    } else {
        success = addSymbol(
            node->left->value,
            node->value,
            getCurrentScope(),
            node->line
        );
    }

    if (!success) {
        char message[200];

        snprintf(message, sizeof(message),
                 "Variable '%s' already declared in this scope",
                 node->left->value);

        reportError(node->line, message);
    }

    if (node->right != NULL) {
        const char *valueType = getExpressionType(node->right);

        if (!areTypesCompatible(node->value, valueType)) {
            reportError(node->line,
                "Type mismatch in variable initialization");
        }
    }
}


// Assignment checking
void checkAssignment(ASTNode *node) {
    if (node == NULL || node->left == NULL)
        return;

    Symbol *symbol =
        findSymbol(node->left->value, getCurrentScope());

    if (symbol == NULL) {
        char message[200];

        snprintf(message, sizeof(message),
                 "Assignment to undeclared variable '%s'",
                 node->left->value);

        reportError(node->line, message);

        getExpressionType(node->right);
        return;
    }

    const char *expressionType =
        getExpressionType(node->right);

    if (!areTypesCompatible(symbol->type, expressionType)) {
        char message[250];

        snprintf(message, sizeof(message),
                 "Type mismatch: cannot assign %s to %s variable '%s'",
                 expressionType,
                 symbol->type,
                 node->left->value);

        reportError(node->line, message);
    }
}


// Array access checking
void checkArrayAccess(ASTNode *node) {
    if (node == NULL || node->left == NULL)
        return;

    Symbol *symbol =
        findSymbol(node->left->value, getCurrentScope());

    if (symbol == NULL) {
        char message[200];

        snprintf(message, sizeof(message),
                 "Undeclared array '%s'", node->left->value);

        reportError(node->line, message);
        return;
    }

    if (!symbol->isArray) {
        reportError(node->line,
            "Array indexing used on a non-array variable");
    }

    if (node->right != NULL) {
        const char *indexType = getExpressionType(node->right);

        if (strcmp(indexType, "int") != 0 &&
            !isUnknown(indexType)) {
            reportError(node->line,
                "Array index must be an integer");
        }
    }
}

void checkArrayDeclaration(ASTNode *node) {
    checkDeclaration(node);
}


// Function declaration checking
void checkFunctionDeclaration(ASTNode *node) {
    if (node == NULL)
        return;

    const char *returnType = node->dataType[0] ?
                             node->dataType : "void";

    int parameterCount = 0;

    for (ASTNode *p = node->parameters;
         p != NULL; p = p->next) {
        parameterCount++;
    }

    if (!addFunctionSymbol(
        node->value,
        returnType,
        parameterCount,
        getCurrentScope(),
        node->line
    )) {
        char message[200];

        snprintf(message, sizeof(message),
                 "Function '%s' already declared in this scope",
                 node->value);

        reportError(node->line, message);
        return;
    }

    enterScope();

    for (ASTNode *p = node->parameters;
         p != NULL; p = p->next) {

        if (p->left != NULL) {
            if (!addSymbol(
                p->left->value,
                p->value,
                getCurrentScope(),
                p->line
            )) {
                reportError(p->line,
                    "Duplicate function parameter");
            }
        }
    }

    performSemanticAnalysis(node->body);

    exitScope();
}


// Function call checking
void checkFunctionCall(ASTNode *node) {
    if (node == NULL)
        return;

    Symbol *function = findFunction(node->value);

    if (function == NULL) {
        char message[200];

        snprintf(message, sizeof(message),
                 "Call to undeclared function '%s'",
                 node->value);

        reportError(node->line, message);
    } else {
        int argumentCount = 0;

        for (ASTNode *arg = node->arguments;
             arg != NULL; arg = arg->next) {
            argumentCount++;
            getExpressionType(arg);
        }

        if (argumentCount != function->parameterCount) {
            reportError(node->line,
                "Function argument count does not match its declaration");
        }
    }
}


// Return statement checking
void checkReturnStatement(ASTNode *node) {
    if (node != NULL && node->left != NULL) {
        getExpressionType(node->left);
    }
}


// Break and continue checking
void checkBreakContinue(ASTNode *node) {
    if (node == NULL)
        return;

    if (node->type == NODE_BREAK && breakableDepth == 0) {
        reportError(node->line,
            "break statement used outside a loop or switch");
    }

    if (node->type == NODE_CONTINUE && loopDepth == 0) {
        reportError(node->line,
            "continue statement used outside a loop");
    }
}


// General expression checking
void checkExpression(ASTNode *node) {
    getExpressionType(node);
}


// Main semantic analysis
void performSemanticAnalysis(ASTNode *root) {
    if (root == NULL)
        return;

    switch (root->type) {

        case NODE_PROGRAM:
            performSemanticAnalysis(root->body);
            break;

        case NODE_BLOCK:
            enterScope();
            performSemanticAnalysis(root->body);
            exitScope();
            break;

        case NODE_DECLARATION:
            checkDeclaration(root);
            break;

        case NODE_ASSIGNMENT:
            checkAssignment(root);
            break;

        case NODE_PRINT:
            checkExpression(root->left);
            break;

        case NODE_INPUT:
            if (root->left != NULL)
                getExpressionType(root->left);
            break;

        case NODE_IF:
            checkExpression(root->condition);
            performSemanticAnalysis(root->body);
            performSemanticAnalysis(root->elseBody);
            break;

        case NODE_WHILE:
        case NODE_DO_WHILE:
            checkExpression(root->condition);

            loopDepth++;
            breakableDepth++;

            performSemanticAnalysis(root->body);

            loopDepth--;
            breakableDepth--;
            break;

        case NODE_FOR:
            if (root->init != NULL) {
                if (root->init->type == NODE_DECLARATION)
                    checkDeclaration(root->init);
                else
                    checkAssignment(root->init);
            }

            if (root->condition != NULL)
                checkExpression(root->condition);

            loopDepth++;
            breakableDepth++;

            performSemanticAnalysis(root->body);

            loopDepth--;
            breakableDepth--;

            if (root->update != NULL)
                checkAssignment(root->update);

            break;

        case NODE_SWITCH:
            checkExpression(root->condition);

            breakableDepth++;
            performSemanticAnalysis(root->body);
            breakableDepth--;
            break;

        case NODE_CASE:
        case NODE_DEFAULT:
            if (root->condition != NULL)
                checkExpression(root->condition);

            performSemanticAnalysis(root->body);
            break;

        case NODE_BREAK:
        case NODE_CONTINUE:
            checkBreakContinue(root);
            break;

        case NODE_FUNCTION:
            checkFunctionDeclaration(root);
            break;

        case NODE_RETURN:
            checkReturnStatement(root);
            break;

        case NODE_CALL:
            checkFunctionCall(root);
            break;

        case NODE_ARRAY_ACCESS:
            checkArrayAccess(root);
            break;

        case NODE_CLASS:
            enterScope();
            performSemanticAnalysis(root->body);
            exitScope();
            break;

        case NODE_BINARY:
        case NODE_UNARY:
        case NODE_NUMBER:
        case NODE_CHAR:
        case NODE_STRING:
        case NODE_BOOLEAN:
        case NODE_IDENTIFIER:
            checkExpression(root);
            break;

        default:
            break;
    }

    performSemanticAnalysis(root->next);
}


// Display semantic results
void displaySemanticErrors(void) {
    printf("\nTotal Semantic Errors: %d\n", semanticErrors);

    if (semanticErrors == 0) {
        printf("Semantic analysis successful!\n");
    }
}
