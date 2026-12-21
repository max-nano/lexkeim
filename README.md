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

## Roadmap

- [x] Lexical Analysis (Lexer)
- [x] Syntax Analysis (Parser & AST)
- [x] AST Evaluation (Tree-Walking Interpreter)
- [ ] Semantic Analysis
- [ ] Code Generation
- [ ] Source File Processing
- [ ] Command-Line Interface (CLI)

## Build

Requirements:

- GCC with C17 support

```sh
gcc -std=c17 -Wall -Wextra src/main.c src/lexer.c src/token.c src/parser.c src/ast.c src/evaluator.c -o lexkeimc
```

## Run

Windows (PowerShell):

```powershell
.\lexkeimc.exe
```

Linux:

```sh
./lexkeimc
```

The current implementation tokenizes and parses a hardcoded arithmetic expression, constructs an Abstract Syntax Tree (AST) and evaluates it using a recursive tree-walking interpreter.

## Example

Source expression:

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
- Operator precedence and associativity testing
- Boundary value analysis
- Signed integer overflow testing
- Division-by-zero testing
- Dynamic token buffer growth
- Recursive error propagation testing

### Memory Analysis

```bash
valgrind --leak-check=full --show-leak-kinds=all ./lexkeimc
```

## Project Goals

- Learn compiler development from the ground up.
- Design and implement an independent programming language.
- Build a modular and maintainable compiler.
- Support Windows and Linux.
