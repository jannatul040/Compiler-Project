# CodeClash
### A Compiler-Based Source Code Comparison and Analysis System

## 1. Introduction

CodeClash is a compiler-based system that analyzes and compares two source programs. It performs lexical analysis, syntax analysis, semantic analysis, generates Three Address Code (TAC), calculates code metrics, and compares the programs.

## 2. Features

- Lexical Analysis using Flex
- Syntax Analysis using Bison
- Abstract Syntax Tree (AST) Generation
- Symbol Table Management
- Semantic Analysis and Type Checking
- Three Address Code (TAC) Generation
- Code Metrics Calculation
- Source Code Comparison
- Efficiency Verdict

## 3. Technologies Used

- C
- Flex
- Bison
- GCC

## 4. Project Structure

The project contains the following source files:

- `lexer.l` – Lexical analyzer
- `parser.y` – Syntax analyzer
- `lex.yy.c` – Generated lexer file
- `parser.tab.c` and `parser.tab.h` – Generated parser files
- `semantic.c` and `semantic.h` – Semantic analysis
- `symbol_table.c` and `symbol_table.h` – Symbol table management
- `tac.c` and `tac.h` – Three Address Code generation
- `metrics.c` and `metrics.h` – Code metrics calculation
- `comparison.c` and `comparison.h` – Program comparison
- `main.c` – Main program
- `samples/` – Sample source programs
- `README.md` – Project documentation

## 5. How to Build

Open PowerShell in the project directory and run:

```powershell
.\build.bat
```

## 6. How to Run

Run the following command:

```powershell
.\codeclash.exe samples\battle_A.mc samples\battle_B.mc
```

The system processes both programs and displays their analysis and comparison results.

## 7. Output

CodeClash displays:

- Syntax analysis results
- Abstract Syntax Tree
- Semantic analysis results
- Symbol table
- Three Address Code
- Code metrics
- Program similarity
- Efficiency verdict

## 8. Sample Programs

The `samples` folder contains example programs for testing different compiler features, including declarations, expressions, conditions, loops, and semantic errors.

## 9. Authors

Compiler Construction Project

**Project Name:** CodeClash