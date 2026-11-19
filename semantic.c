
#include <stdio.h>
#include <string.h>

#include "semantic.h"
#include "symbol_table.h"
int semanticErrorCount = 0;

// Check whether a type is numeric
int isNumeric(const char *type)
{
    return strcmp(type, "int") == 0 ||
           strcmp(type, "float") == 0;
}

// Find the data type of an expression
const char *getExpressionType(ASTNode *node)
{
    if (node == NULL)
        return "error";

    // Identifier: get its type from the symbol table
    if (node->type == NODE_IDENTIFIER)
    {
        int position = findSymbol(node->value);

        if (position == -1)
        {
            semanticErrorCount++;
            printf("Semantic Error: Variable '%s' is not declared.\n",
                   node->value);
            return "error";
        }

        return table[position].type;
    }

    // Number: determine whether it is int or float
    if (node->type == NODE_NUMBER)
    {
        if (strchr(node->value, '.') != NULL)
            return "float";

        return "int";
    }

    // Binary operation
    if (node->type == NODE_BINARY)
    {
        const char *leftType = getExpressionType(node->left);
        const char *rightType = getExpressionType(node->right);

        if (strcmp(leftType, "error") == 0 ||
            strcmp(rightType, "error") == 0)
        {
            return "error";
        }

        // Check arithmetic operators
        if (strcmp(node->value, "+") == 0 ||
            strcmp(node->value, "-") == 0 ||
            strcmp(node->value, "*") == 0 ||
            strcmp(node->value, "/") == 0)
        {
            if (!isNumeric(leftType) || !isNumeric(rightType))
            {
                semanticErrorCount++;
                printf("Semantic Error: Invalid types in arithmetic expression.\n");
                return "error";
            }

            // If either operand is float, result is float
            if (strcmp(leftType, "float") == 0 ||
                strcmp(rightType, "float") == 0)
            {
                return "float";
            }

            return "int";
        }

        // Check comparison operators
        if (strcmp(node->value, "<") == 0 ||
            strcmp(node->value, ">") == 0 ||
            strcmp(node->value, "<=") == 0 ||
            strcmp(node->value, ">=") == 0 ||
            strcmp(node->value, "==") == 0 ||
            strcmp(node->value, "!=") == 0)
        {
            if (!isNumeric(leftType) || !isNumeric(rightType))
            {
               semanticErrorCount++; 
                printf("Semantic Error: Invalid types in comparison.\n");
                return "error";
            }

            // Comparison result is represented as int
            return "int";
        }
    }

    return "error";
}

// Analyze AST nodes
void analyzeNode(ASTNode *node)
{
    if (node == NULL)
        return;

    switch (node->type)
    {
        case NODE_PROGRAM:
            analyzeNode(node->left);
            break;

        // Variable declaration
        case NODE_DECLARATION:
        {
            int added = addSymbol(node->value, node->dataType);

            if (node->left != NULL)
            {
                const char *expressionType =
                    getExpressionType(node->left);

                if (added && strcmp(expressionType, "error") != 0 &&
                    strcmp(node->dataType, expressionType) != 0)
                {
                    semanticErrorCount++;
                    printf("Semantic Error: Cannot assign %s to %s variable '%s'.\n",
                           expressionType, node->dataType, node->value);
                }
            }

            break;
        }

        // Variable assignment
        case NODE_ASSIGNMENT:
        {
            int position = findSymbol(node->value);

            const char *expressionType =
                getExpressionType(node->left);

            if (position == -1)
            {   
                semanticErrorCount++;
                printf("Semantic Error: Variable '%s' is not declared.\n",
                       node->value);
            }
            else if (strcmp(expressionType, "error") != 0 &&
                     strcmp(table[position].type, expressionType) != 0)
            {
                semanticErrorCount++;
                printf("Semantic Error: Cannot assign %s to %s variable '%s'.\n",
                       expressionType, table[position].type, node->value);
            }

            break;
        }

        // If statement
        case NODE_IF:
            getExpressionType(node->left);
            analyzeNode(node->right);
            analyzeNode(node->third);
            break;

        // While loop
        case NODE_WHILE:
            getExpressionType(node->left);
            analyzeNode(node->right);
            break;

        // Print statement
        case NODE_PRINT:
            getExpressionType(node->left);
            break;

        // Enter and exit a block scope
        case NODE_BLOCK:
            enterScope();
            analyzeNode(node->left);
            exitScope();
            break;

        default:
            break;
    }

    // Analyze the next statement
    analyzeNode(node->next);
}

// Main semantic analysis function
void analyzeSemantics(ASTNode *root)
{
    semanticErrorCount = 0;

    printf("\n===== SEMANTIC ANALYSIS =====\n");

    analyzeNode(root);

    printf("\n===== SEMANTIC ANALYSIS FINISHED =====\n");

    printf("\nTotal Semantic Errors: %d\n", semanticErrorCount);

    displayTable();
}