
#include <stdio.h>
#include <stdlib.h>

#include "ast.h"
#include "semantic.h"
#include "symbol_table.h"
#include "tac.h"
#include "parser.tab.h"

extern FILE *yyin;
extern ASTNode *root;

int yyparse(void);
int yylex(void);
int yylex_destroy(void);
void yyrestart(FILE *input_file);

int lineNumber = 1;

int main(int argc, char *argv[]) {

    printf("\n");
    printf("========================================\n");
    printf("             MINICOMPILER\n");
    printf("========================================\n");

    if (argc < 2) {
        printf("Usage: compiler.exe <source_file>\n");
        return 1;
    }

    // =====================================
    // OPEN SOURCE FILE
    // =====================================

    FILE *sourceFile = fopen(argv[1], "r");

    if (sourceFile == NULL) {
        printf("Error: Cannot open source file!\n");
        return 1;
    }

    printf("\nInput File: %s\n", argv[1]);

    root = NULL;

    // =====================================
    // PHASE 1: LEXICAL ANALYSIS
    // =====================================

    printf("\n========================================\n");
    printf("[PHASE 1] LEXICAL ANALYSIS\n");
    printf("========================================\n");

    printf("Recognized tokens:\n");

    lineNumber = 1;
    yyin = sourceFile;
    yyrestart(sourceFile);

    int token;

    while ((token = yylex()) != 0) {

        // Free token text because this pass only displays tokens.
        if (token == NUMBER_TOKEN ||
            token == IDENTIFIER_TOKEN ||
            token == STRING_TOKEN ||
            token == CHAR_TOKEN) {

            free(yylval.text);
            yylval.text = NULL;
        }
    }

    // Destroy the first lexer instance.
    yylex_destroy();

    fclose(sourceFile);

    // =====================================
    // REOPEN SOURCE FILE FOR PARSING
    // =====================================

    sourceFile = fopen(argv[1], "r");

    if (sourceFile == NULL) {
        printf("Error: Cannot reopen source file!\n");
        return 1;
    }

    yyin = sourceFile;
    lineNumber = 1;

    yyrestart(sourceFile);

    // =====================================
    // PHASE 2: SYNTAX ANALYSIS
    // =====================================

    printf("\n========================================\n");
    printf("[PHASE 2] SYNTAX ANALYSIS\n");
    printf("========================================\n");

    int parseResult = yyparse();

    if (parseResult != 0 || root == NULL) {

        printf("Syntax analysis failed.\n");
        printf("Compilation stopped due to syntax errors.\n");

        if (root != NULL)
            freeAST(root);

        fclose(sourceFile);
        yylex_destroy();

        return 1;
    }

    printf("Syntax analysis successful!\n");

    // =====================================
    // PHASE 3: AST GENERATION
    // =====================================

    printf("\n========================================\n");
    printf("[PHASE 3] AST GENERATION\n");
    printf("========================================\n");

    printAST(root);

    // =====================================
    // PERFORM SEMANTIC ANALYSIS
    // =====================================

    initializeSemanticAnalysis();
    performSemanticAnalysis(root);

    // =====================================
    // PHASE 4: SYMBOL TABLE
    // =====================================

    printf("\n========================================\n");
    printf("[PHASE 4] SYMBOL TABLE\n");
    printf("========================================\n");

    displaySymbolTable();

    // =====================================
    // PHASE 5: SEMANTIC ANALYSIS
    // =====================================

    printf("\n========================================\n");
    printf("[PHASE 5] SEMANTIC ANALYSIS\n");
    printf("========================================\n");

    displaySemanticErrors();

    if (getSemanticErrorCount() > 0) {

        printf("\nCompilation stopped due to semantic errors.\n");

        freeAST(root);
        fclose(sourceFile);
        yylex_destroy();

        return 1;
    }

    // =====================================
    // PHASE 6: THREE ADDRESS CODE
    // =====================================

    printf("\n========================================\n");
    printf("[PHASE 6] THREE ADDRESS CODE GENERATION\n");
    printf("========================================\n");

    initializeTAC();
    generateTAC(root);
    displayTAC();

    // =====================================
    // COMPILATION COMPLETE
    // =====================================

    printf("\n========================================\n");
    printf("       COMPILATION SUCCESSFUL!\n");
    printf("========================================\n");

    freeAST(root);
    fclose(sourceFile);
    yylex_destroy();

    return 0;
}
