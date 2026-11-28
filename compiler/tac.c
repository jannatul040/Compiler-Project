
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tac.h"

#define MAX_TAC_LINES 2000
#define MAX_LINE_LENGTH 300
#define MAX_CONTROL_DEPTH 100

static char tacLines[MAX_TAC_LINES][MAX_LINE_LENGTH];
static int tacCount = 0;
static int tempCount = 0;
static int labelCount = 0;

static char tempBuffer[30];
static char labelBuffer[30];

static char breakLabels[MAX_CONTROL_DEPTH][30];
static char continueLabels[MAX_CONTROL_DEPTH][30];
static int controlDepth = 0;


// Add a TAC instruction
static void addTAC(const char *line) {
    if (tacCount >= MAX_TAC_LINES) {
        printf("TAC storage limit reached!\n");
        return;
    }

    snprintf(tacLines[tacCount],
             MAX_LINE_LENGTH, "%s", line);

    tacCount++;
}


// Generate temporary variable
const char* newTemp(void) {
    snprintf(tempBuffer, sizeof(tempBuffer),
             "t%d", ++tempCount);

    return tempBuffer;
}


// Generate label
const char* newLabel(void) {
    snprintf(labelBuffer, sizeof(labelBuffer),
             "L%d", ++labelCount);

    return labelBuffer;
}


// Internal temporary generator
static void makeTemp(char *buffer, size_t size) {
    snprintf(buffer, size, "%s", newTemp());
}


// Internal label generator
static void makeLabel(char *buffer, size_t size) {
    snprintf(buffer, size, "%s", newLabel());
}


// Add a control-flow context
static void pushControl(const char *breakLabel,
                        const char *continueLabel) {
    if (controlDepth >= MAX_CONTROL_DEPTH)
        return;

    snprintf(breakLabels[controlDepth],
             sizeof(breakLabels[controlDepth]),
             "%s", breakLabel ? breakLabel : "");

    snprintf(continueLabels[controlDepth],
             sizeof(continueLabels[controlDepth]),
             "%s", continueLabel ? continueLabel : "");

    controlDepth++;
}


static void popControl(void) {
    if (controlDepth > 0)
        controlDepth--;
}


// Generate expression into caller-provided buffer
static void generateExpression(ASTNode *node,
                               char *result,
                               size_t resultSize);


// Generate argument list
static void generateArguments(ASTNode *node,
                              char *result,
                              size_t resultSize) {
    result[0] = '\0';

    while (node != NULL) {
        char argument[100];

        generateExpression(node, argument, sizeof(argument));

        if (result[0] != '\0')
            strncat(result, ", ",
                    resultSize - strlen(result) - 1);

        strncat(result, argument,
                resultSize - strlen(result) - 1);

        node = node->next;
    }
}


// Generate expression TAC
static void generateExpression(ASTNode *node,
                               char *result,
                               size_t resultSize) {
    if (node == NULL) {
        snprintf(result, resultSize, "");
        return;
    }

    char left[100];
    char right[100];
    char line[MAX_LINE_LENGTH];
    char temp[30];

    switch (node->type) {

        case NODE_NUMBER:
        case NODE_IDENTIFIER:
        case NODE_BOOLEAN:
        case NODE_CHAR:
        case NODE_STRING:
        case NODE_THIS:
        case NODE_SUPER:
            snprintf(result, resultSize, "%s", node->value);
            return;

        case NODE_UNARY:
            generateExpression(node->left, left, sizeof(left));

            if (strcmp(node->value, "++") == 0 ||
                strcmp(node->value, "--") == 0) {

                makeTemp(temp, sizeof(temp));

                snprintf(line, sizeof(line),
                         "%s = %s %s 1",
                         temp,
                         left,
                         strcmp(node->value, "++") == 0 ? "+" : "-");

                addTAC(line);

                snprintf(line, sizeof(line),
                         "%s = %s", left, temp);

                addTAC(line);

                snprintf(result, resultSize, "%s", left);
                return;
            }

            makeTemp(temp, sizeof(temp));

            snprintf(line, sizeof(line),
                     "%s = %s%s",
                     temp, node->value, left);

            addTAC(line);

            snprintf(result, resultSize, "%s", temp);
            return;

        case NODE_BINARY:
            generateExpression(node->left, left, sizeof(left));
            generateExpression(node->right, right, sizeof(right));

            makeTemp(temp, sizeof(temp));

            snprintf(line, sizeof(line),
                     "%s = %s %s %s",
                     temp, left, node->value, right);

            addTAC(line);

            snprintf(result, resultSize, "%s", temp);
            return;

        case NODE_ARRAY_ACCESS:
            generateExpression(node->left, left, sizeof(left));
            generateExpression(node->right, right, sizeof(right));

            snprintf(result, resultSize, "%s[%s]", left, right);
            return;

        case NODE_CALL: {
            char arguments[200];

            generateArguments(node->arguments,
                             arguments, sizeof(arguments));

            makeTemp(temp, sizeof(temp));

            snprintf(line, sizeof(line),
                     "%s = CALL %s(%s)",
                     temp, node->value, arguments);

            addTAC(line);

            snprintf(result, resultSize, "%s", temp);
            return;
        }

        case NODE_NEW:
            snprintf(line, sizeof(line),
                     "NEW %s", node->value);

            addTAC(line);

            snprintf(result, resultSize, "new_%s", node->value);
            return;

        case NODE_MEMBER_ACCESS:
            generateExpression(node->left, left, sizeof(left));

            snprintf(result, resultSize,
                     "%s.%s", left, node->value);
            return;

        default:
            snprintf(result, resultSize, "%s", node->value);
            return;
    }
}


// Generate statement TAC
static void generateStatement(ASTNode *node) {
    while (node != NULL) {

        char line[MAX_LINE_LENGTH];
        char condition[100];

        switch (node->type) {

            case NODE_PROGRAM:
            case NODE_BLOCK:
                generateStatement(node->body);
                break;


            // DECLARATION
            case NODE_DECLARATION:
                if (node->left != NULL) {

                    snprintf(line, sizeof(line),
                             "DECLARE %s %s",
                             node->value,
                             node->left->value);

                    addTAC(line);

                    if (node->right != NULL) {
                        char value[100];

                        generateExpression(
                            node->right, value, sizeof(value));

                        snprintf(line, sizeof(line),
                                 "%s = %s",
                                 node->left->value, value);

                        addTAC(line);
                    }
                }
                break;


            // ASSIGNMENT
            case NODE_ASSIGNMENT:
                if (node->left != NULL) {

                    char value[100];

                    generateExpression(
                        node->right, value, sizeof(value));

                    snprintf(line, sizeof(line),
                             "%s = %s",
                             node->left->value, value);

                    addTAC(line);
                }
                break;


            // PRINT
            case NODE_PRINT: {
                char value[100];

                generateExpression(
                    node->left, value, sizeof(value));

                snprintf(line, sizeof(line),
                         "PRINT %s", value);

                addTAC(line);
                break;
            }


            // INPUT
            case NODE_INPUT: {
                char value[100];

                generateExpression(
                    node->left, value, sizeof(value));

                snprintf(line, sizeof(line),
                         "READ %s", value);

                addTAC(line);
                break;
            }


            // IF / ELSE
            case NODE_IF: {
                char falseLabel[30];
                char endLabel[30];

                generateExpression(
                    node->condition,
                    condition,
                    sizeof(condition));

                makeLabel(falseLabel, sizeof(falseLabel));

                if (node->elseBody != NULL) {

                    makeLabel(endLabel, sizeof(endLabel));

                    snprintf(line, sizeof(line),
                             "IF_FALSE %s GOTO %s",
                             condition, falseLabel);

                    addTAC(line);

                    generateStatement(node->body);

                    snprintf(line, sizeof(line),
                             "GOTO %s", endLabel);

                    addTAC(line);

                    snprintf(line, sizeof(line),
                             "%s:", falseLabel);

                    addTAC(line);

                    generateStatement(node->elseBody);

                    snprintf(line, sizeof(line),
                             "%s:", endLabel);

                    addTAC(line);

                } else {

                    snprintf(line, sizeof(line),
                             "IF_FALSE %s GOTO %s",
                             condition, falseLabel);

                    addTAC(line);

                    generateStatement(node->body);

                    snprintf(line, sizeof(line),
                             "%s:", falseLabel);

                    addTAC(line);
                }

                break;
            }


            // WHILE
            case NODE_WHILE: {
                char startLabel[30];
                char endLabel[30];

                makeLabel(startLabel, sizeof(startLabel));
                makeLabel(endLabel, sizeof(endLabel));

                snprintf(line, sizeof(line),
                         "%s:", startLabel);

                addTAC(line);

                generateExpression(
                    node->condition,
                    condition,
                    sizeof(condition));

                snprintf(line, sizeof(line),
                         "IF_FALSE %s GOTO %s",
                         condition, endLabel);

                addTAC(line);

                pushControl(endLabel, startLabel);

                generateStatement(node->body);

                popControl();

                snprintf(line, sizeof(line),
                         "GOTO %s", startLabel);

                addTAC(line);

                snprintf(line, sizeof(line),
                         "%s:", endLabel);

                addTAC(line);

                break;
            }


            // DO-WHILE
            case NODE_DO_WHILE: {
                char startLabel[30];
                char conditionLabel[30];
                char endLabel[30];

                makeLabel(startLabel, sizeof(startLabel));
                makeLabel(conditionLabel, sizeof(conditionLabel));
                makeLabel(endLabel, sizeof(endLabel));

                snprintf(line, sizeof(line),
                         "%s:", startLabel);

                addTAC(line);

                pushControl(endLabel, conditionLabel);

                generateStatement(node->body);

                popControl();

                snprintf(line, sizeof(line),
                         "%s:", conditionLabel);

                addTAC(line);

                generateExpression(
                    node->condition,
                    condition,
                    sizeof(condition));

                snprintf(line, sizeof(line),
                         "IF_TRUE %s GOTO %s",
                         condition, startLabel);

                addTAC(line);

                snprintf(line, sizeof(line),
                         "%s:", endLabel);

                addTAC(line);

                break;
            }


            // FOR
            case NODE_FOR: {
                char startLabel[30];
                char updateLabel[30];
                char endLabel[30];

                makeLabel(startLabel, sizeof(startLabel));
                makeLabel(updateLabel, sizeof(updateLabel));
                makeLabel(endLabel, sizeof(endLabel));

                if (node->init != NULL)
                    generateStatement(node->init);

                snprintf(line, sizeof(line),
                         "%s:", startLabel);

                addTAC(line);

                if (node->condition != NULL) {

                    generateExpression(
                        node->condition,
                        condition,
                        sizeof(condition));

                    snprintf(line, sizeof(line),
                             "IF_FALSE %s GOTO %s",
                             condition, endLabel);

                    addTAC(line);
                }

                pushControl(endLabel, updateLabel);

                generateStatement(node->body);

                popControl();

                snprintf(line, sizeof(line),
                         "%s:", updateLabel);

                addTAC(line);

                if (node->update != NULL)
                    generateStatement(node->update);

                snprintf(line, sizeof(line),
                         "GOTO %s", startLabel);

                addTAC(line);

                snprintf(line, sizeof(line),
                         "%s:", endLabel);

                addTAC(line);

                break;
            }


            // BREAK
            case NODE_BREAK:
                if (controlDepth > 0) {
                    snprintf(line, sizeof(line),
                             "GOTO %s",
                             breakLabels[controlDepth - 1]);

                    addTAC(line);
                }
                break;


            // CONTINUE
            case NODE_CONTINUE:
                if (controlDepth > 0 &&
                    continueLabels[controlDepth - 1][0] != '\0') {

                    snprintf(line, sizeof(line),
                             "GOTO %s",
                             continueLabels[controlDepth - 1]);

                    addTAC(line);
                }
                break;


            // SWITCH / CASE / DEFAULT
            case NODE_SWITCH: {
                char endLabel[30];

                makeLabel(endLabel, sizeof(endLabel));

                generateExpression(
                    node->condition,
                    condition,
                    sizeof(condition));

                pushControl(endLabel, "");

                // Case nodes generate comparisons and jumps.
                generateStatement(node->body);

                popControl();

                snprintf(line, sizeof(line),
                         "%s:", endLabel);

                addTAC(line);

                break;
            }

            case NODE_CASE: {
                char caseLabel[30];
                char nextLabel[30];
                char caseValue[100];

                makeLabel(caseLabel, sizeof(caseLabel));
                makeLabel(nextLabel, sizeof(nextLabel));

                generateExpression(
                    node->condition,
                    caseValue,
                    sizeof(caseValue));

                // The switch expression is supplied by the
                // enclosing switch node in a full switch parser.
                // CASE_VALUE is an intermediate placeholder.
                snprintf(line, sizeof(line),
                         "CASE_VALUE %s", caseValue);

                addTAC(line);

                snprintf(line, sizeof(line),
                         "%s:", caseLabel);

                addTAC(line);

                generateStatement(node->body);

                break;
            }

            case NODE_DEFAULT:
                generateStatement(node->body);
                break;


            // FUNCTION
            case NODE_FUNCTION:
                snprintf(line, sizeof(line),
                         "FUNCTION %s BEGIN", node->value);

                addTAC(line);

                generateStatement(node->body);

                snprintf(line, sizeof(line),
                         "FUNCTION %s END", node->value);

                addTAC(line);

                break;


            // RETURN
            case NODE_RETURN:
                if (node->left != NULL) {
                    char value[100];

                    generateExpression(
                        node->left, value, sizeof(value));

                    snprintf(line, sizeof(line),
                             "RETURN %s", value);
                } else {
                    snprintf(line, sizeof(line), "RETURN");
                }

                addTAC(line);
                break;


            // CLASS
            case NODE_CLASS:
                snprintf(line, sizeof(line),
                         "CLASS %s BEGIN", node->value);

                addTAC(line);

                generateStatement(node->body);

                snprintf(line, sizeof(line),
                         "CLASS %s END", node->value);

                addTAC(line);

                break;


            // EMPTY STATEMENT
            case NODE_EMPTY:
                break;


            default:
                break;
        }

        node = node->next;
    }
}


// Initialize TAC generator
void initializeTAC(void) {
    tacCount = 0;
    tempCount = 0;
    labelCount = 0;
    controlDepth = 0;
}


// Generate TAC
void generateTAC(ASTNode *root) {
    initializeTAC();
    generateStatement(root);
}


// Display TAC
void displayTAC(void) {
    printf("\n===== THREE ADDRESS CODE =====\n");

    for (int i = 0; i < tacCount; i++) {
        printf("%s\n", tacLines[i]);
    }
}


// Get number of TAC instructions
int getTACCount(void) {
    return tacCount;
}


// Clear TAC
void clearTAC(void) {
    tacCount = 0;
    tempCount = 0;
    labelCount = 0;
    controlDepth = 0;
}
