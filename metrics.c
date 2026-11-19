#include <stdio.h>
#include <string.h>

#include "metrics.h"

static void traverse_ast(ASTNode *node, CodeMetrics *m)
{
    if (node == NULL)
        return;

    m->ast_nodes++;

    if (node->type == NODE_DECLARATION) m->total_variables++;
    if (node->type == NODE_BINARY)      m->total_operators++;
    if (node->type == NODE_IF)          m->total_conditions++;
    if (node->type == NODE_WHILE)       m->total_loops++;

    traverse_ast(node->left, m);
    traverse_ast(node->right, m);
    traverse_ast(node->third, m);   /* else branch */
    traverse_ast(node->next, m);
}

void calculate_metrics(ASTNode *root, TACProgram *tac, CodeMetrics *m,
                       int token_count, int syntax_errors, int semantic_errors)
{
    memset(m, 0, sizeof(CodeMetrics));

    traverse_ast(root, m);

    m->total_tokens     = token_count;
    m->tac_instructions = tac->count;
    m->syntax_errors    = syntax_errors;
    m->semantic_errors  = semantic_errors;

    /* Cyclomatic complexity = 1 + decision point */
    m->complexity = 1 + m->total_conditions + m->total_loops;
}

void print_metrics(CodeMetrics *m)
{
    printf("\n===== CODE METRICS =====\n");
    printf("Total Tokens: %d\n", m->total_tokens);
    printf("Total Variables: %d\n", m->total_variables);
    printf("AST Nodes: %d\n", m->ast_nodes);
    printf("TAC Instructions: %d\n", m->tac_instructions);
    printf("Total Operators: %d\n", m->total_operators);
    printf("If Statements: %d\n", m->total_conditions);
    printf("Loops: %d\n", m->total_loops);
    printf("Complexity: %d\n", m->complexity);
    printf("Syntax Errors: %d\n", m->syntax_errors);
    printf("Semantic Errors: %d\n", m->semantic_errors);
}
