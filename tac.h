#ifndef TAC_H
#define TAC_H

#include "ast.h"

#define MAX_TAC 500
#define MAX_LINE 256

typedef struct {
    char instructions[MAX_TAC][MAX_LINE];
    int count;
    int temp_count;   /* t1, t2, ... */
    int label_count;  /* L1, L2, ... */
} TACProgram;

void generate_tac(ASTNode *root, TACProgram *tac);
void print_tac(TACProgram *tac);

#endif
