
#include <stdio.h>
#include <string.h>
#include "symbol_table.h"

#define MAX_SCOPES 500

static Symbol symbols[MAX_SYMBOLS];
static int symbolCount = 0;

static int scopeParents[MAX_SCOPES];
static int scopeCount = 1;
static int currentScope = 0;


// Initialize symbol table
void initializeSymbolTable(void) {
    symbolCount = 0;
    scopeCount = 1;
    currentScope = 0;

    for (int i = 0; i < MAX_SCOPES; i++) {
        scopeParents[i] = -1;
    }

    scopeParents[0] = -1;
}


// Check duplicate declaration in the same scope
static int isDuplicate(const char *name, int scope) {
    for (int i = 0; i < symbolCount; i++) {
        if (symbols[i].scope == scope &&
            strcmp(symbols[i].name, name) == 0) {
            return 1;
        }
    }

    return 0;
}


// Add a symbol
int addSymbol(const char *name, const char *type,
              int scope, int line) {

    if (name == NULL || type == NULL ||
        symbolCount >= MAX_SYMBOLS) {
        return 0;
    }

    if (isDuplicate(name, scope)) {
        return 0;
    }

    Symbol *symbol = &symbols[symbolCount];

    memset(symbol, 0, sizeof(Symbol));

    strncpy(symbol->name, name, MAX_NAME_LENGTH - 1);
    strncpy(symbol->type, type, MAX_TYPE_LENGTH - 1);

    symbol->scope = scope;
    symbol->line = line;
    symbol->kind = SYMBOL_VARIABLE;

    symbol->isArray = 0;
    symbol->arraySize = 0;

    symbol->parameterCount = 0;
    symbol->returnType[0] = '\0';

    symbol->isPublic = 0;
    symbol->isStatic = 0;

    symbolCount++;

    return 1;
}


// Add an array
int addArraySymbol(const char *name, const char *type,
                   int size, int scope, int line) {

    if (!addSymbol(name, type, scope, line)) {
        return 0;
    }

    Symbol *symbol = &symbols[symbolCount - 1];

    symbol->kind = SYMBOL_ARRAY;
    symbol->isArray = 1;
    symbol->arraySize = size;

    return 1;
}


// Add a function
int addFunctionSymbol(const char *name,
                      const char *returnType,
                      int parameterCount,
                      int scope,
                      int line) {

    if (!addSymbol(name, returnType, scope, line)) {
        return 0;
    }

    Symbol *symbol = &symbols[symbolCount - 1];

    symbol->kind = SYMBOL_FUNCTION;
    symbol->parameterCount = parameterCount;

    strncpy(symbol->returnType,
            returnType, MAX_TYPE_LENGTH - 1);

    return 1;
}


// Find symbol in current scope or parent scopes
Symbol* findSymbol(const char *name, int scope) {

    if (name == NULL) {
        return NULL;
    }

    int searchScope = scope;

    while (searchScope >= 0 && searchScope < scopeCount) {

        for (int i = symbolCount - 1; i >= 0; i--) {

            if (symbols[i].scope == searchScope &&
                strcmp(symbols[i].name, name) == 0) {

                return &symbols[i];
            }
        }

        searchScope = scopeParents[searchScope];
    }

    return NULL;
}


// Find a symbol in any scope
Symbol* findSymbolInAnyScope(const char *name) {

    if (name == NULL) {
        return NULL;
    }

    for (int i = symbolCount - 1; i >= 0; i--) {
        if (strcmp(symbols[i].name, name) == 0) {
            return &symbols[i];
        }
    }

    return NULL;
}


// Find a function
Symbol* findFunction(const char *name) {

    Symbol *symbol = findSymbolInAnyScope(name);

    if (symbol != NULL && symbol->kind == SYMBOL_FUNCTION) {
        return symbol;
    }

    return NULL;
}


// Enter a new scope
void enterScope(void) {

    if (scopeCount >= MAX_SCOPES) {
        printf("Maximum scope limit reached!\n");
        return;
    }

    int newScope = scopeCount++;

    scopeParents[newScope] = currentScope;

    currentScope = newScope;
}


// Exit current scope
void exitScope(void) {

    if (currentScope != 0) {
        currentScope = scopeParents[currentScope];
    }
}


// Get current scope
int getCurrentScope(void) {
    return currentScope;
}


// Check whether a symbol exists
int isSymbolDeclared(const char *name, int scope) {
    return findSymbol(name, scope) != NULL;
}


// Get symbol type
const char* getSymbolType(const char *name, int scope) {

    Symbol *symbol = findSymbol(name, scope);

    if (symbol == NULL) {
        return NULL;
    }

    return symbol->type;
}


// Display simplified symbol table
void displaySymbolTable(void) {

    printf("\n===== SYMBOL TABLE =====\n");

    printf("%-18s %-12s %-15s %-8s\n",
           "Name", "Type", "Kind", "Line");

    printf("----------------------------------------------------------\n");

    for (int i = 0; i < symbolCount; i++) {

        const char *kindName = "VARIABLE";

        switch (symbols[i].kind) {
            case SYMBOL_VARIABLE:
                kindName = "VARIABLE";
                break;

            case SYMBOL_ARRAY:
                kindName = "ARRAY";
                break;

            case SYMBOL_FUNCTION:
                kindName = "FUNCTION";
                break;

            case SYMBOL_PARAMETER:
                kindName = "PARAMETER";
                break;

            case SYMBOL_CLASS:
                kindName = "CLASS";
                break;
        }

        printf("%-18s %-12s %-15s %-8d\n",
               symbols[i].name,
               symbols[i].type,
               kindName,
               symbols[i].line);
    }
}


// Clear symbol table
void clearSymbolTable(void) {
    initializeSymbolTable();
}
