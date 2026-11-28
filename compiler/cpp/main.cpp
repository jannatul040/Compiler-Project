
#include <cstdio>
#include <cstdlib>

extern "C" {
    #include "../ast.h"
    #include "../semantic.h"
    #include "../symbol_table.h"
    #include "../tac.h"
    #include "parser.tab.h"

    extern FILE *yyin;
    extern ASTNode *root;

    int yyparse(void);
    int yylex_destroy(void);

    int lineNumber = 1;
}

int main(int argc, char *argv[]) {

    printf("\n");
    printf("========================================\n");
    printf("          C++ MINI COMPILER\n");
    printf("========================================\n");

    if (argc < 2) {
        printf("Usage: compiler_cpp.exe <source_file>\n");
        return 1;
    }

    yyin = fopen(argv[1], "r");

    if (yyin == NULL) {
        printf("Error: Cannot open source file!\n");
        return 1;
    }

    printf("\nInput File: %s\n", argv[1]);

    lineNumber = 1;
    root = NULL;

    // PHASE 1: LEXICAL ANALYSIS
    printf("\n========================================\n");
    printf("[PHASE 1] LEXICAL ANALYSIS\n");
    printf("========================================\n");
    printf("Recognized tokens:\n");

    // PHASE 2: SYNTAX ANALYSIS
    int parseResult = yyparse();

    if (parseResult != 0 || root == NULL) {

        printf("\n========================================\n");
        printf("[PHASE 2] SYNTAX ANALYSIS\n");
        printf("========================================\n");

        printf("Syntax analysis failed.\n");
        printf("Compilation stopped due to syntax errors.\n");

        if (root != NULL)
            freeAST(root);

        fclose(yyin);
        yylex_destroy();

        return 1;
    }

    printf("\n========================================\n");
    printf("[PHASE 2] SYNTAX ANALYSIS\n");
    printf("========================================\n");
    printf("Syntax analysis successful!\n");

    // PHASE 3: AST GENERATION
    printf("\n========================================\n");
    printf("[PHASE 3] AST GENERATION\n");
    printf("========================================\n");

    printAST(root);

    // Initialize and perform semantic analysis
    // This populates the symbol table.
    initializeSemanticAnalysis();
    performSemanticAnalysis(root);

    // PHASE 4: SYMBOL TABLE
    printf("\n========================================\n");
    printf("[PHASE 4] SYMBOL TABLE\n");
    printf("========================================\n");

    displaySymbolTable();

    // PHASE 5: SEMANTIC ANALYSIS
    printf("\n========================================\n");
    printf("[PHASE 5] SEMANTIC ANALYSIS\n");
    printf("========================================\n");

    displaySemanticErrors();

    if (getSemanticErrorCount() > 0) {

        printf("\nCompilation stopped due to semantic errors.\n");

        freeAST(root);
        fclose(yyin);
        yylex_destroy();

        return 1;
    }

    // PHASE 6: THREE ADDRESS CODE
    printf("\n========================================\n");
    printf("[PHASE 6] THREE ADDRESS CODE GENERATION\n");
    printf("========================================\n");

    initializeTAC();
    generateTAC(root);
    displayTAC();

    printf("\n========================================\n");
    printf("       COMPILATION SUCCESSFUL!\n");
    printf("========================================\n");

    freeAST(root);
    fclose(yyin);
    yylex_destroy();

    return 0;
}
