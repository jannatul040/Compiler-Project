

#include <stdio.h>
#include <string.h>
#include "symbol_table.h"
extern int semanticErrorCount;

// Symbol table
struct Symbol table[MAX_SYMBOLS];

int count = 0;
int currentScope = 0;

// Search for a variable
int findSymbol(const char name[])
{
    for (int i = count - 1; i >= 0; i--)
    {
        if (strcmp(table[i].name, name) == 0)
        {
            if (table[i].scope <= currentScope)
            {
                return i;
            }
        }
    }

    return -1;
}

// Add a variable
int addSymbol(const char name[], const char type[])
{
    // Check duplicate declaration in current scope
    for (int i = count - 1; i >= 0; i--)
    {
        if (table[i].scope == currentScope &&
    strcmp(table[i].name, name) == 0)
{
    semanticErrorCount++;

    printf("Semantic Error: Variable '%s' already declared.\n", name);
    return 0;
}
    }

    if (count >= MAX_SYMBOLS)
{
    semanticErrorCount++;

    printf("Error: Symbol table is full.\n");
    return 0;
}

    snprintf(table[count].name, sizeof(table[count].name), "%s", name);
    snprintf(table[count].type, sizeof(table[count].type), "%s", type);

    table[count].scope = currentScope;

    count++;

    return 1;
}

// Check whether a variable is declared
void checkDeclaration(const char name[])
{
    if (findSymbol(name) == -1)
    {
        printf("Semantic Error: '%s' is not declared.\n", name);
    }
    else
    {
        printf("'%s' is declared. Usage is valid.\n", name);
    }
}

// Check assignment data types
void checkType(const char name[], const char valueType[])
{
    int position = findSymbol(name);

    if (position == -1)
    {
        printf("Semantic Error: '%s' is not declared.\n", name);
        return;
    }

    if (strcmp(table[position].type, valueType) == 0)
    {
        printf("Assignment is valid.\n");
    }
    else
    {
        printf("Semantic Error: Type mismatch!\n");
        printf("Cannot assign %s to %s.\n",
               valueType, table[position].type);
    }
}

// Enter a new scope
void enterScope(void)
{
    currentScope++;
}

// Exit the current scope
void exitScope(void)
{
    if (currentScope == 0)
    {
        printf("Error: Cannot exit global scope.\n");
        return;
    }

    // Remove variables declared in the current scope
    for (int i = 0; i < count; )
    {
        if (table[i].scope == currentScope)
        {
            // Shift remaining symbols to the left
            for (int j = i; j < count - 1; j++)
            {
                table[j] = table[j + 1];
            }

            count--;
        }
        else
        {
            i++;
        }
    }

    currentScope--;
}

// Display symbol table
void displayTable(void)
{
    printf("\n========== SYMBOL TABLE ==========\n");

    printf("%-15s %-15s %-10s\n",
           "Variable", "Data Type", "Scope");

    printf("------------------------------------------\n");

    for (int i = 0; i < count; i++)
    {
        printf("%-15s %-15s %-10d\n",
               table[i].name,
               table[i].type,
               table[i].scope);
    }

    printf("==========================================\n");
}


// Reset table (duita program ek ek kore check korar jonno)
void resetSymbolTable(void)
{
    count = 0;
    currentScope = 0;
}
