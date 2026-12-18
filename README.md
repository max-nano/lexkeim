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

## Roadmap

- [x] Lexical Analysis (Lexer)
- [x] Syntax Analysis (Parser & AST)
- [ ] AST Evaluation (Tree-Walking Interpreter)
- [ ] Semantic Analysis
- [ ] Code Generation
- [ ] Source File Processing
- [ ] Command-Line Interface (CLI)

## Build

Requirements:

- GCC with C17 support

```sh
gcc -std=c17 -Wall -Wextra src/main.c src/lexer.c src/token.c src/parser.c src/ast.c -o lexkeimc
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

The current implementation tokenizes and parses a hardcoded arithmetic expression, constructs an Abstract Syntax Tree (AST) and displays its hierarchical structure.

## Testing

- Tested on Windows and Linux
- Valid and invalid arithmetic expressions
- Integer literal overflow detection
- Dynamic token buffer growth
- Nested expressions and operator precedence
- Memory leak detection using Valgrind (Linux)

### Memory Analysis

```bash
valgrind --leak-check=full --show-leak-kinds=all ./lexkeimc
```

## Project Goals

- Learn compiler development from the ground up.
- Design and implement an independent programming language.
- Build a modular and maintainable compiler.
- Support Windows and Linux.
