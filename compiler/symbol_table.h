
#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#define MAX_SYMBOLS 1000
#define MAX_NAME_LENGTH 100
#define MAX_TYPE_LENGTH 30
#define MAX_PARAMETERS 50

// Types of symbols
typedef enum {
    SYMBOL_VARIABLE,
    SYMBOL_ARRAY,
    SYMBOL_FUNCTION,
    SYMBOL_PARAMETER,
    SYMBOL_CLASS
} SymbolKind;

// Structure for storing symbols
typedef struct {
    char name[MAX_NAME_LENGTH];
    char type[MAX_TYPE_LENGTH];

    int scope;
    int line;

    // Symbol information
    SymbolKind kind;

    // Array information
    int isArray;
    int arraySize;

    // Function information
    int parameterCount;
    char returnType[MAX_TYPE_LENGTH];

    // Access information
    int isPublic;
    int isStatic;

} Symbol;


// Initialize and clear symbol table
void initializeSymbolTable(void);
void clearSymbolTable(void);


// Add symbols
int addSymbol(
    const char *name,
    const char *type,
    int scope,
    int line
);

int addArraySymbol(
    const char *name,
    const char *type,
    int size,
    int scope,
    int line
);

int addFunctionSymbol(
    const char *name,
    const char *returnType,
    int parameterCount,
    int scope,
    int line
);


// Find symbols
Symbol* findSymbol(const char *name, int scope);

Symbol* findSymbolInAnyScope(const char *name);

Symbol* findFunction(const char *name);


// Scope management
void enterScope(void);
void exitScope(void);

int getCurrentScope(void);


// Display symbol table
void displaySymbolTable(void);


// Get symbol information
int isSymbolDeclared(const char *name, int scope);

const char* getSymbolType(const char *name, int scope);

#endif
