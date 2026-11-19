#ifndef METRICS_H
#define METRICS_H

#include "ast.h"
#include "tac.h"

typedef struct {
    int total_tokens;
    int total_variables;
    int ast_nodes;
    int tac_instructions;
    int total_operators;
    int total_conditions;   /* if statement */
    int total_loops;        /* while statement */
    int complexity;
    int syntax_errors;
    int semantic_errors;
} CodeMetrics;

void calculate_metrics(ASTNode *root, TACProgram *tac, CodeMetrics *metrics,
                       int token_count, int syntax_errors, int semantic_errors);

void print_metrics(CodeMetrics *metrics);

#endif
