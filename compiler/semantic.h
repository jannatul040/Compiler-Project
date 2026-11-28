
#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "ast.h"
#include "symbol_table.h"

// Initialize semantic analysis
void initializeSemanticAnalysis(void);

// Main semantic analysis
void performSemanticAnalysis(ASTNode *root);

// Declaration and assignment checks
void checkDeclaration(ASTNode *node);
void checkAssignment(ASTNode *node);

// Expression checking
void checkExpression(ASTNode *node);

// Array checking
void checkArrayAccess(ASTNode *node);
void checkArrayDeclaration(ASTNode *node);

// Function checking
void checkFunctionDeclaration(ASTNode *node);
void checkFunctionCall(ASTNode *node);
void checkReturnStatement(ASTNode *node);

// Control-flow checking
void checkBreakContinue(ASTNode *node);

// Type checking
int areTypesCompatible(const char *targetType,
                       const char *sourceType);

const char* getExpressionType(ASTNode *node);

// Error reporting
void displaySemanticErrors(void);
int getSemanticErrorCount(void);

#endif
