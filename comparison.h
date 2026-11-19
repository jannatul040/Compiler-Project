
#ifndef COMPARISON_H
#define COMPARISON_H

#include "ast.h"
#include "tac.h"

typedef struct {

    double similarity;

    int same_instructions;

    int different_instructions;

    char status[64];

} BattleResult;


void compare_programs(
    ASTNode *ast_a,
    ASTNode *ast_b,
    const TACProgram *tac_a,
    const TACProgram *tac_b,
    BattleResult *result
);


void print_battle_result(
    const BattleResult *result
);

#endif
