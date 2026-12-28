# Lexkeim

Lexkeim is a programming language and compiler project written in C17.

The project aims to explore programming language design, compiler development and low-level programming by building a compiler from scratch.

## Development Status

Lexkeim is currently in early development.

## Implemented Features

- Lexical analysis (tokenization)
- Integer literals
- Arithmetic operators
- Parentheses and nested expressions
- Whitespace handling
- Dynamic token buffer
- Integer literal overflow detection
- End-of-file token
- Basic lexical and syntax error reporting
- Recursive descent parser
- EBNF-based expression grammar
- Operator precedence and left associativity
- Abstract Syntax Tree (AST) construction
- Recursive AST traversal and visualization
- Dynamic memory management
- AST evaluation (tree-walking interpreter)
- Signed integer arithmetic
- Arithmetic overflow prevention
- Division-by-zero detection
- Recursive error propagation
- Source file processing (.lexk)
- Dynamic source buffer allocation
- Allocation size overflow prevention
- File I/O error handling
- Explicit memory ownership contracts
- Const correctness in the lexer
- Public API documentation

## Roadmap

- [x] Lexical Analysis (Lexer)
- [x] Syntax Analysis (Parser & AST)
- [x] AST Evaluation (Tree-Walking Interpreter)
- [x] Source File Processing
- [ ] Command-Line Interface (CLI)
- [ ] Semantic Analysis
- [ ] Code Generation

## Project Structure

```text
lexkeim/
├── examples/
│   └── arithmetic.lexk
├── src/
│   ├── ast.c
│   ├── ast.h
│   ├── evaluator.c
│   ├── evaluator.h
│   ├── lexer.c
│   ├── lexer.h
│   ├── main.c
│   ├── parser.c
│   ├── parser.h
│   ├── source.c
│   ├── source.h
│   ├── token.c
│   └── token.h
├── .gitattributes
├── .gitignore
└── README.md
```

## Build

Requirements:

- GCC with C17 support

```sh
gcc -std=c17 -Wall -Wextra src/main.c src/lexer.c src/token.c src/parser.c src/ast.c src/evaluator.c src/source.c -o lexkeimc
```

## Run

Run Lexkeim from the project root directory.

Windows (PowerShell):

```powershell
.\lexkeimc.exe
```

Linux:

```sh
./lexkeimc
```

The current implementation reads the source file `examples/arithmetic.lexk`, tokenizes and parses its contents, constructs an Abstract Syntax Tree (AST) and evaluates it using a recursive tree-walking interpreter.

The source file path is currently hardcoded. Command-line support for specifying source files is planned.

## Example

Source file (`examples/arithmetic.lexk`):

```text
10 + 20 * 30
```

Abstract Syntax Tree:

```text
TOKEN_PLUS
    NUMBER: 10
    TOKEN_MULTIPLY
        NUMBER: 20
        NUMBER: 30
```

Evaluation result:

```text
610
```

## Testing

- Compiler frontend tested on Windows and Linux
- Memory leak analysis using Valgrind (Linux)
- 29 manual evaluator test cases successfully completed on Windows
- 8 manual integration test cases successfully completed on Windows
- Operator precedence and associativity testing
- Boundary value analysis
- Signed integer overflow testing
- Division-by-zero testing
- Dynamic token buffer growth
- Recursive error propagation testing
- Empty source file testing
- Missing source file testing
- Source file processing and evaluation pipeline testing

### Memory Analysis

```bash
valgrind --leak-check=full --show-leak-kinds=all ./lexkeimc
```

## Project Goals

- Learn compiler development from the ground up.
- Design and implement an independent programming language.
- Build a modular and maintainable compiler.
- Support Windows and Linux.
