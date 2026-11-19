
#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#define MAX_SYMBOLS 100

struct Symbol {
    char name[50];
    char type[20];
    int scope;
};

extern struct Symbol table[MAX_SYMBOLS];
extern int count;
extern int currentScope;

int findSymbol(const char name[]);
int addSymbol(const char name[], const char type[]);

void checkDeclaration(const char name[]);
void checkType(const char name[], const char valueType[]);

void enterScope(void);
void exitScope(void);
void displayTable(void);
void resetSymbolTable(void);

#endif
