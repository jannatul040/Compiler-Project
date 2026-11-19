#include <stdio.h>
#include <string.h>

#include "tac.h"

#define OPERAND 64

static void add_instruction(TACProgram *tac, const char *instruction)
{
    if (tac->count >= MAX_TAC) {
        printf("TAC limit exceeded!\n");
        return;
    }
    snprintf(tac->instructions[tac->count], MAX_LINE, "%s", instruction);
    tac->count++;
}

static void new_temp(TACProgram *tac, char *temp)
{
    tac->temp_count++;
    snprintf(temp, OPERAND, "t%d", tac->temp_count);
}

static void new_label(TACProgram *tac, char *label)
{
    tac->label_count++;
    snprintf(label, OPERAND, "L%d", tac->label_count);
}

/* Expression -> result te operand (number / variable / temp) rakhe */
static void gen_expr(ASTNode *node, TACProgram *tac, char *result)
{
    if (node == NULL) {
        strcpy(result, "0");
        return;
    }

    switch (node->type) {
        case NODE_NUMBER:
        case NODE_IDENTIFIER:
            snprintf(result, OPERAND, "%s", node->value);
            break;

        case NODE_BINARY: {
            char left[OPERAND], right[OPERAND], temp[OPERAND];
            char ins[MAX_LINE];

            gen_expr(node->left, tac, left);
            gen_expr(node->right, tac, right);
            new_temp(tac, temp);

            snprintf(ins, sizeof(ins), "%s = %s %s %s",
                     temp, left, node->value, right);
            add_instruction(tac, ins);

            snprintf(result, OPERAND, "%s", temp);
            break;
        }

        default:
            strcpy(result, "0");
            break;
    }
}

static void gen_list(ASTNode *node, TACProgram *tac);

/* Ekta statement (next follow kore na) */
static void gen_one(ASTNode *node, TACProgram *tac)
{
    char value[OPERAND];
    char ins[MAX_LINE];

    if (node == NULL)
        return;

    switch (node->type) {

        case NODE_DECLARATION:
            /* "int x;" -- initial value nai, tai kono instruction nai */
            if (node->left != NULL) {
                gen_expr(node->left, tac, value);
                snprintf(ins, sizeof(ins), "%s = %s", node->value, value);
                add_instruction(tac, ins);
            }
            break;

        case NODE_ASSIGNMENT:
            gen_expr(node->left, tac, value);
            snprintf(ins, sizeof(ins), "%s = %s", node->value, value);
            add_instruction(tac, ins);
            break;

        case NODE_PRINT:
            gen_expr(node->left, tac, value);
            snprintf(ins, sizeof(ins), "print %s", value);
            add_instruction(tac, ins);
            break;

        case NODE_BLOCK:
            gen_list(node->left, tac);
            break;

        case NODE_IF: {
            char cond[OPERAND], l_else[OPERAND], l_end[OPERAND];

            gen_expr(node->left, tac, cond);
            new_label(tac, l_else);

            snprintf(ins, sizeof(ins), "ifFalse %s goto %s", cond, l_else);
            add_instruction(tac, ins);

            gen_one(node->right, tac);

            if (node->third != NULL) {
                new_label(tac, l_end);

                snprintf(ins, sizeof(ins), "goto %s", l_end);
                add_instruction(tac, ins);

                snprintf(ins, sizeof(ins), "%s:", l_else);
                add_instruction(tac, ins);

                gen_one(node->third, tac);

                snprintf(ins, sizeof(ins), "%s:", l_end);
                add_instruction(tac, ins);
            } else {
                snprintf(ins, sizeof(ins), "%s:", l_else);
                add_instruction(tac, ins);
            }
            break;
        }

        case NODE_WHILE: {
            char cond[OPERAND], l_start[OPERAND], l_end[OPERAND];

            new_label(tac, l_start);
            new_label(tac, l_end);

            snprintf(ins, sizeof(ins), "%s:", l_start);
            add_instruction(tac, ins);

            gen_expr(node->left, tac, cond);

            snprintf(ins, sizeof(ins), "ifFalse %s goto %s", cond, l_end);
            add_instruction(tac, ins);

            gen_one(node->right, tac);

            snprintf(ins, sizeof(ins), "goto %s", l_start);
            add_instruction(tac, ins);

            snprintf(ins, sizeof(ins), "%s:", l_end);
            add_instruction(tac, ins);
            break;
        }

        default:
            break;
    }
}

static void gen_list(ASTNode *node, TACProgram *tac)
{
    while (node != NULL) {
        gen_one(node, tac);
        node = node->next;
    }
}

void generate_tac(ASTNode *root, TACProgram *tac)
{
    memset(tac, 0, sizeof(TACProgram));

    if (root == NULL)
        return;

    if (root->type == NODE_PROGRAM)
        gen_list(root->left, tac);
    else
        gen_list(root, tac);
}

void print_tac(TACProgram *tac)
{
    int i;

    printf("\n===== THREE ADDRESS CODE =====\n");

    for (i = 0; i < tac->count; i++)
        printf("%d. %s\n", i + 1, tac->instructions[i]);
}
