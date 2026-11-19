
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "comparison.h"

#define MAX_VARS 100

typedef struct {

    char names[MAX_VARS][64];

    int count;

} VariableMap;


// Collect variable names from AST (nested block/if/while soho)

static void collect_variables(
    ASTNode *node,
    VariableMap *map
) {
    int i;

    if (node == NULL) {
        return;
    }

    if (node->type == NODE_DECLARATION) {

        int exists = 0;

        for (i = 0; i < map->count; i++) {
            if (strcmp(map->names[i], node->value) == 0) {
                exists = 1;
                break;
            }
        }

        if (!exists && map->count < MAX_VARS) {
            snprintf(map->names[map->count], 64, "%s", node->value);
            map->count++;
        }
    }

    collect_variables(node->left, map);
    collect_variables(node->right, map);
    collect_variables(node->third, map);
    collect_variables(node->next, map);
}


// Find variable index

static int find_variable(
    VariableMap *map,
    const char *name
) {

    int i;

    for (i = 0; i < map->count; i++) {

        if (
            strcmp(map->names[i], name) == 0
        ) {

            return i;
        }
    }

    return -1;
}


// Normalize TAC instruction

static void normalize_instruction(
    const char *source,
    char *output,
    size_t size,
    VariableMap *map
) {

    int i = 0;

    int j = 0;

    while (
        source[i] != '\0' &&
        j < (int)size - 1
    ) {

        if (
            isalpha((unsigned char)source[i]) ||
            source[i] == '_'
        ) {

            char word[64];

            int k = 0;

            while (
                isalnum((unsigned char)source[i]) ||
                source[i] == '_'
            ) {

                if (k < 63) {

                    word[k++] = source[i];
                }

                i++;
            }

            word[k] = '\0';

            int index = find_variable(map, word);

            if (index >= 0) {

                j += snprintf(
                    output + j,
                    size - j,
                    "VAR%d",
                    index + 1
                );

            } else {

                j += snprintf(
                    output + j,
                    size - j,
                    "%s",
                    word
                );
            }

        } else {

            output[j++] = source[i++];
        }
    }

    output[j] = '\0';
}


// Compare two programs

void compare_programs(
    ASTNode *ast_a,
    ASTNode *ast_b,
    const TACProgram *tac_a,
    const TACProgram *tac_b,
    BattleResult *result
) {

    VariableMap map_a = {0};

    VariableMap map_b = {0};

    int same = 0;

    int i;

    int min_count =
        tac_a->count < tac_b->count
        ? tac_a->count
        : tac_b->count;

    int max_count =
        tac_a->count > tac_b->count
        ? tac_a->count
        : tac_b->count;


    collect_variables(ast_a, &map_a);

    collect_variables(ast_b, &map_b);


    for (i = 0; i < min_count; i++) {

        char line_a[256];

        char line_b[256];

        normalize_instruction(
            tac_a->instructions[i],
            line_a,
            sizeof(line_a),
            &map_a
        );

        normalize_instruction(
            tac_b->instructions[i],
            line_b,
            sizeof(line_b),
            &map_b
        );

        if (strcmp(line_a, line_b) == 0) {

            same++;
        }
    }


    result->same_instructions = same;

    result->different_instructions =
        max_count - same;


    if (max_count == 0) {

        result->similarity = 100.0;

    } else {

        result->similarity =
            (double)same / max_count * 100.0;
    }


    if (result->similarity >= 99.999) {

        strcpy(
            result->status,
            "Structurally Equivalent"
        );

    } else if (result->similarity >= 80.0) {

        strcpy(
            result->status,
            "Highly Similar"
        );

    } else {

        strcpy(
            result->status,
            "Different Programs"
        );
    }
}


// Print Battle Result

void print_battle_result(
    const BattleResult *result
) {

    printf("\n===== CODECLASH BATTLE RESULT =====\n");

    printf(
        "Similarity: %.2f%%\n",
        result->similarity
    );

    printf(
        "Same Instructions: %d\n",
        result->same_instructions
    );

    printf(
        "Different Instructions: %d\n",
        result->different_instructions
    );

    printf(
        "Status: %s\n",
        result->status
    );
}
