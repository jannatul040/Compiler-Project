/*
 * CodeClash - Final Integrated Compiler
 *
 * Usage:  codeclash.exe programA.mc programB.mc
 *
 * Pipeline (prottek program er jonno):
 *   Member 1: Lexer -> Parser -> AST
 *   Member 2: Symbol Table -> Semantic Analysis
 *   Member 3: TAC -> Metrics   (tarpor duita program Comparison)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "ast.h"
#include "semantic.h"
#include "symbol_table.h"
#include "tac.h"
#include "metrics.h"
#include "comparison.h"

/* ---- Member 1 er parser/lexer theke ---- */
extern int yyparse(void);
extern void yyrestart(FILE *f);
extern int yylineno;
extern ASTNode *root;

typedef struct {
    const char  *name;
    ASTNode     *ast;
    TACProgram   tac;
    CodeMetrics  metrics;
    int          syntax_errors;
    int          semantic_errors;
} ProgramInfo;


/* File er token count (lexer er sathe same rule) */
static int count_tokens(const char *path)
{
    FILE *f = fopen(path, "r");
    int c, tokens = 0;

    if (f == NULL)
        return 0;

    c = fgetc(f);
    while (c != EOF) {
        if (isspace(c)) {
            c = fgetc(f);
        } else if (c == '/') {
            int n = fgetc(f);
            if (n == '/') {                       /* comment */
                while (n != '\n' && n != EOF) n = fgetc(f);
                c = fgetc(f);
            } else {                              /* divide */
                tokens++;
                c = n;
            }
        } else if (isalpha(c) || c == '_') {      /* ID / keyword */
            tokens++;
            while (isalnum(c) || c == '_') c = fgetc(f);
        } else if (isdigit(c)) {                  /* number */
            tokens++;
            while (isdigit(c) || c == '.') c = fgetc(f);
        } else if (c == '=' || c == '!' || c == '<' || c == '>') {
            int n = fgetc(f);
            tokens++;
            if (n == '=') c = fgetc(f);           /* ==, !=, <=, >= */
            else          c = n;
        } else {                                  /* + - * ( ) { } ; */
            tokens++;
            c = fgetc(f);
        }
    }

    fclose(f);
    return tokens;
}


static void process_program(ProgramInfo *p, const char *label, const char *path)
{
    FILE *f;
    int tokens;

    memset(p, 0, sizeof(ProgramInfo));
    p->name = path;

    printf("\n############################################\n");
    printf("#  %s : %s\n", label, path);
    printf("############################################\n");

    f = fopen(path, "r");
    if (f == NULL) {
        printf("Cannot open file: %s\n", path);
        p->syntax_errors = 1;
        return;
    }

    tokens = count_tokens(path);

    /* ---- Member 1: Lexer + Parser + AST ---- */
    root = NULL;
    yylineno = 1;
    yyrestart(f);

    if (yyparse() != 0) {
        printf("\nProgram rejected (syntax error)!\n");
        p->syntax_errors = 1;
        fclose(f);
        p->ast = NULL;
        return;
    }
    fclose(f);

    p->ast = root;
    root = NULL;

    printf("\nSyntax Analysis: SUCCESS!\n");
    printf("\n===== ABSTRACT SYNTAX TREE =====\n");
    printAST(p->ast, 0);

    /* ---- Member 2: Semantic Analysis ---- */
resetSymbolTable();
analyzeSemantics(p->ast);
p->semantic_errors = semanticErrorCount;

/* Stop if semantic errors are found */
if (p->semantic_errors > 0) {
    printf("\nProgram rejected (semantic errors)!\n");
    return;
}

/* ---- Member 3: TAC + Metrics ---- */
generate_tac(p->ast, &p->tac);
print_tac(&p->tac);

calculate_metrics(p->ast, &p->tac, &p->metrics,
                  tokens, p->syntax_errors, p->semantic_errors);
print_metrics(&p->metrics);
}


static void print_verdict(ProgramInfo *a, ProgramInfo *b)
{
    printf("\n===== EFFICIENCY VERDICT =====\n");
    printf("%-22s %10s %10s\n", "", "Code A", "Code B");
    printf("%-22s %10d %10d\n", "TAC Instructions",
           a->metrics.tac_instructions, b->metrics.tac_instructions);
    printf("%-22s %10d %10d\n", "Complexity",
           a->metrics.complexity, b->metrics.complexity);

    if (a->metrics.tac_instructions < b->metrics.tac_instructions)
        printf("Winner: Code A (fewer TAC instructions)\n");
    else if (b->metrics.tac_instructions < a->metrics.tac_instructions)
        printf("Winner: Code B (fewer TAC instructions)\n");
    else if (a->metrics.complexity < b->metrics.complexity)
        printf("Winner: Code A (lower complexity)\n");
    else if (b->metrics.complexity < a->metrics.complexity)
        printf("Winner: Code B (lower complexity)\n");
    else
        printf("Result: Draw\n");
}


int main(int argc, char *argv[])
{
    ProgramInfo a, b;
    BattleResult result;

    printf("\n================================\n");
    printf("       CODECLASH SYSTEM\n");
    printf("================================\n");

    if (argc != 3) {
        printf("\nUsage: %s <programA.mc> <programB.mc>\n", argv[0]);
        return 1;
    }

    process_program(&a, "CODE A", argv[1]);
    process_program(&b, "CODE B", argv[2]);

    if (a.ast == NULL || b.ast == NULL ||
    a.syntax_errors > 0 || b.syntax_errors > 0 ||
    a.semantic_errors > 0 || b.semantic_errors > 0) {

    printf("\nComparison skipped: Both programs must pass "
           "syntax and semantic analysis.\n");

} else {
    compare_programs(a.ast, b.ast, &a.tac, &b.tac, &result);
    print_battle_result(&result);
    print_verdict(&a, &b);
}

    freeAST(a.ast);
    freeAST(b.ast);

    printf("\nExecution Completed!\n");
    return 0;
}
