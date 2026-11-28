# MiniCompiler

**A Web-Based Multi-Language Mini Compiler**

## Project Overview

MiniCompiler is a web-based compiler project developed as part of the Compiler Construction course.

The system allows users to write source code in C, C++, and Java through a simple web interface and view the results of different compiler phases.

The project demonstrates the fundamental concepts of compiler construction, including lexical analysis, syntax analysis, symbol table management, semantic analysis, and intermediate code generation.

The main goal of this project is to provide an interactive environment for understanding how a compiler processes source code step by step.

## Features

- Supports C, C++, and Java.
- Web-based code editor.
- Lexical Analysis using Flex.
- Syntax Analysis using Bison.
- Abstract Syntax Tree (AST) generation.
- Symbol Table management.
- Semantic Analysis and error detection.
- Intermediate Code Generation using Three Address Code (TAC).
- Displays compiler phase outputs through the website.
- Provides compilation error information.

## Technologies Used

| Technology | Purpose |
|---|---|
| C | Compiler implementation |
| C++ | Compiler implementation |
| Java | Compiler implementation |
| Flex | Lexical analyzer generation |
| Bison | Parser generation |
| Python | Backend development |
| Flask | Web application framework |
| HTML | Webpage structure |
| CSS | Webpage styling |
| JavaScript | Frontend functionality |

## Compiler Phases

### 1. Lexical Analysis

Converts source code into tokens such as keywords, identifiers, operators, and literals.

### 2. Syntax Analysis

Checks whether the sequence of tokens follows the grammar rules of the selected programming language.

### 3. Abstract Syntax Tree (AST)

Creates a tree-like representation of the program structure.

### 4. Symbol Table

Stores information about declared variables, functions, and other symbols, including their types and declaration locations.

### 5. Semantic Analysis

Checks the meaning of the program, including declaration and type-related errors.

### 6. Intermediate Code Generation

Generates Three Address Code (TAC), an intermediate representation of the source program.

## Team Members

| Member | Student ID | Responsibilities |
|---|---|---|
| Member 1 | 232-115-040 | Lexical Analysis and Syntax Analysis |
| Member 2 | 232-115-036 | AST, Symbol Table and Semantic Analysis |
| Member 3 | 232-115-003 | Three Address Code Generation and Web Integration |

## Project Structure

```text
MiniCompiler/
│
├── app.py
│
├── compiler/
│   ├── cpp/
│   │   ├── lexer.l
│   │   ├── parser.y
│   │   └── main.cpp
│   │
│   ├── java/
│   │   ├── lexer.l
│   │   ├── parser.y
│   │   └── main.c
│   │
│   ├── ast.c
│   ├── ast.h
│   ├── compiler.exe
│   ├── lex.yy.c
│   ├── lexer.l
│   ├── main.c
│   ├── parser.tab.c
│   ├── parser.tab.h
│   ├── parser.y
│   ├── semantic.c
│   ├── semantic.h
│   ├── symbol_table.c
│   ├── symbol_table.h
│   ├── tac.c
│   └── tac.h
│
└── frontend/
    ├── index.html
    ├── script.js
    └── style.css
```

## Requirements

To run MiniCompiler, the following tools and software are required:

- Python 3
- Flask
- GCC Compiler
- G++ Compiler
- Flex
- Bison
- Web Browser (Google Chrome, Firefox, or Microsoft Edge)

### Python Dependencies

Install Flask using:

```bash
pip install flask
```

## Installation and Setup

Follow these steps to set up MiniCompiler on your local machine.

### Step 1: Clone the Repository

```bash
git clone YOUR_REPOSITORY_URL
```

### Step 2: Navigate to the Project Directory

```bash
cd MiniCompiler
```

### Step 3: Create a Virtual Environment

```bash
python -m venv .venv
```

### Step 4: Activate the Virtual Environment

For Windows:

```powershell
.venv\Scripts\activate
```

### Step 5: Install Dependencies

```bash
pip install flask
```

## Building the Compilers

Before running the website, the compiler executables must be generated using Flex, Bison, GCC, and G++.

The generated executables must be placed in their expected locations:

- `compiler/compiler.exe`
- `compiler/cpp/compiler_cpp.exe`
- `compiler/java/compiler_java.exe`

The compiler source files are located in their respective directories.

## How to Run

After completing the installation and building the compilers, follow these steps:

### Step 1: Start the Flask Application

Open a terminal in the project directory and run:

```bash
python app.py
```

### Step 2: Open the Website

Open your web browser and visit:

```text
http://127.0.0.1:5000
```

### Step 3: Compile a Program

1. Select a programming language (C, C++, or Java).
2. Write or paste source code into the code editor.
3. Click the **Compile Code** button.
4. View the results of the different compiler phases.

## Sample Input

The following C++ program demonstrates variable declarations, arithmetic operations, output statements, and conditional statements.

```cpp
#include <iostream>
using namespace std;

int main() {
    int age = 22;
    int marks = 85;
    float price = 25.5;

    cout << "Student Information" << endl;
    cout << age << endl;
    cout << marks << endl;
    cout << price << endl;

    int total = age + marks;
    cout << total << endl;

    if (marks >= 50) {
        cout << "Pass";
    } else {
        cout << "Fail";
    }

    return 0;
}
```

## Expected Compiler Results

For a valid program, the compiler should display the results of its supported phases:

- **Lexical Analysis:** Displays the recognized tokens.
- **Syntax Analysis:** Reports successful syntax analysis.
- **Symbol Table:** Displays declared variables and functions with their types, kinds, and declaration line numbers.
- **Semantic Analysis:** Reports semantic errors, if any.
- **Three Address Code:** Displays the generated intermediate code.

For the sample program above, semantic analysis should report zero errors.

## Future Improvements

- Support for additional programming language features.
- Improved error reporting with more detailed explanations.
- Enhanced code editor with syntax highlighting.
- Support for additional compiler optimization techniques.
- More comprehensive testing of different programming constructs.

## Conclusion

MiniCompiler provides an interactive web-based environment for exploring the fundamental phases of compiler construction. By supporting C, C++, and Java, the project demonstrates how source code is processed through lexical analysis, syntax analysis, semantic analysis, and intermediate code generation.

The project aims to make compiler concepts easier to understand through practical implementation and visualization.

## Run the Program (Runtime Output)

After all six MiniCompiler phases succeed, the web backend also invokes the system compiler/runtime to execute the source program and displays stdout in the **Output** tab. This requires `gcc` for C, `g++` for C++, and `javac` plus `java` for Java to be installed and available on PATH. The C MiniCompiler teaching syntax supports numeric `print(expression);` statements; the backend provides a small compatibility macro when running C programs.

Execution is intended only for trusted code on your own computer. This local Flask application does not sandbox arbitrary programs and should not be exposed to the public internet.
