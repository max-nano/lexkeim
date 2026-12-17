# Lexkeim

Lexkeim is a programming language and compiler project written in C17.

The project aims to explore programming language design, compiler development and low-level programming by building a compiler from scratch.

## Development Status

Lexkeim is currently in early development.

## Implemented Features

- Lexical analysis (tokenization)
- Integer literals
- Arithmetic operators
- Parentheses
- Whitespace handling
- Dynamic token buffer
- Integer overflow detection
- End-of-file token
- Basic lexical error reporting

## Roadmap

- [x] Lexical Analysis (Lexer)
- [ ] Syntax Analysis (Parser & AST)
- [ ] Semantic Analysis
- [ ] Code Generation
- [ ] Source File Processing
- [ ] Command-Line Interface (CLI)

## Build

Requirements:

- GCC with C17 support

```sh
gcc -std=c17 -Wall -Wextra src/main.c src/token.c src/lexer.c src/parser.c src/ast.c -o lexkeimc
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

The current implementation tokenizes a hardcoded arithmetic expression.

## Project Goals

- Learn compiler development from the ground up.
- Design and implement an independent programming language.
- Build a modular and maintainable compiler.
- Support Windows and Linux.
