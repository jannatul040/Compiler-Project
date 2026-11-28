
#ifndef TAC_H
#define TAC_H

#include "ast.h"

// Initialize TAC generator
void initializeTAC(void);

// Generate Three Address Code
void generateTAC(ASTNode *root);

// Display generated TAC
void displayTAC(void);

// Clear generated TAC
void clearTAC(void);

// Generate temporary variable names
const char* newTemp(void);

// Generate labels
const char* newLabel(void);

// Get TAC generation status
int getTACCount(void);

#endif
