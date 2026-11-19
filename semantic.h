

#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "ast.h"

// Count semantic errors
extern int semanticErrorCount;

void analyzeSemantics(ASTNode *root);

#endif
