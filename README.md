# MiniLang

[![CI](https://github.com/1kab1/MiniLang/actions/workflows/ci.yml/badge.svg)](https://github.com/1kab1/MiniLang/actions/workflows/ci.yml)

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus)
![CMake](https://img.shields.io/badge/Build-CMake-064F8C?logo=cmake)
![GoogleTest](https://img.shields.io/badge/Testing-GoogleTest-green)
![Tests](https://img.shields.io/badge/Local%20tests-16%2F16%20passing-brightgreen)

A lightweight, tree-walking programming language interpreter built in modern C++17, featuring a handwritten lexer, recursive descent parser, polymorphic abstract syntax tree, and Visitor-based evaluation.

The project demonstrates modern C++ practices, object-oriented design, parsing algorithms, automated testing, and cross-platform build configuration.

## Quick example

```text
let x = 5 * (3 + 2);
let y = x / 5;

print(x);
print(y + 2);

x = x + 10;
print(x);
```

Output:

```text
25
7
35
```

MiniLang can also visualize the abstract syntax tree using its `--ast` option:

```text
(let x (* 5 (+ 3 2)))
(let y (/ x 5))
(print x)
(print (+ y 2))
(set x (+ x 10))
(print x)
```

## Features

- Handwritten lexical analyzer using `std::string_view`
- Recursive descent parser with operator precedence and associativity
- Polymorphic abstract syntax tree with RAII-based memory management
- Visitor design pattern with separate evaluation and AST printing
- Integer arithmetic and unary minus
- Variable declarations and reassignment
- Parenthesized expressions
- Syntax and runtime error handling
- Integer overflow and division-by-zero detection
- 16 GoogleTest unit tests
- CMake build system
- GitHub Actions cross-platform CI configuration

## Architecture

```mermaid
flowchart TD
    A[Source Code] --> B[Lexer]
    B --> C[Token Stream]
    C --> D[Recursive Descent Parser]
    D --> E[Abstract Syntax Tree]
    E --> F[Evaluator Visitor]
    E --> G[AstPrinter Visitor]
    F --> H[Program Output]
    G --> I[AST Representation]
```

### Lexer

Converts source code into a sequence of typed tokens. The lexer borrows the input through `std::string_view`, while individual tokens own their lexemes.

### Abstract Syntax Tree

Expressions are represented through an abstract base class and concrete node types. Child nodes are managed using `std::unique_ptr`, providing deterministic ownership and automatic resource cleanup.

### Parser

A handwritten recursive descent parser transforms tokens into an AST. Separate parsing functions enforce operator precedence, while iterative parsing produces left-associative binary expressions.

### Visitor Pattern

Two independent visitors operate on the same AST:

| Visitor | Responsibility |
|---|---|
| `Evaluator` | Executes expressions and manages variable state |
| `AstPrinter` | Generates a readable prefix representation of the AST |

Double dispatch separates operations from the underlying node hierarchy.

## Getting started

### Prerequisites

- C++17-compatible compiler (GCC, Clang or MSVC)
- CMake 3.16 or later
- Git

### Build

```bash
cmake -S . -B build
cmake --build build --config Debug
```

### Run on Windows

```powershell
.\build\Debug\minilang.exe examples\demo.mini
```

Print the AST:

```powershell
.\build\Debug\minilang.exe --ast examples\demo.mini
```

### Run on Linux or macOS

```bash
./build/minilang examples/demo.mini
```

Print the AST:

```bash
./build/minilang --ast examples/demo.mini
```

Without a source file, MiniLang reads standard input until EOF.

### Build without tests

```bash
cmake -S . -B build -DBUILD_TESTING=OFF
cmake --build build --config Debug
```

## Language specification

MiniLang supports integer arithmetic, global variables, declarations, reassignment, printing and expression statements.

### Grammar

```text
program    := statement* EOF

statement  := 'let' IDENT '=' expression ';'
            | IDENT '=' expression ';'
            | 'print' '(' expression ')' ';'
            | expression ';'

expression := term (('+' | '-') term)*

term       := unary (('*' | '/') unary)*

unary      := '-' unary | primary

primary    := NUMBER
            | IDENT
            | '(' expression ')'
```

### Error handling

The interpreter detects:

- Invalid characters and syntax
- Missing semicolons and parentheses
- Undefined variables
- Duplicate variable declarations
- Division by zero
- Integer overflow on conventional 32-bit integer platforms

Errors terminate execution with a diagnostic message. Previously produced output is not rolled back.

## Testing

The project uses GoogleTest to validate lexical analysis, AST structure, evaluation and error handling.

Build and run the complete test suite:

```bash
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Verified local test results:

```text
100% tests passed, 0 tests failed out of 16
```

Local verification environment:

| Component | Details |
|---|---|
| Operating system | Windows |
| Compiler | MSVC |
| CMake | 4.4.4 |
| Tests passed | 16/16 |
| Tests failed | 0 |
| Total test time | 0.26 seconds |

GitHub Actions automatically builds and tests the project on Windows, Linux and macOS. All three platforms have successfully passed the CI pipeline.

## Project structure

```text
MiniLang/
|-- .github/
|   `-- workflows/
|       `-- ci.yml
|-- include/
|   |-- Token.hpp
|   |-- Lexer.hpp
|   |-- Expr.hpp
|   |-- ExprVisitor.hpp
|   |-- Parser.hpp
|   |-- Evaluator.hpp
|   `-- AstPrinter.hpp
|-- src/
|   |-- main.cpp
|   |-- Lexer.cpp
|   |-- Parser.cpp
|   |-- Evaluator.cpp
|   `-- AstPrinter.cpp
|-- tests/
|   |-- LexerTests.cpp
|   |-- ParserTests.cpp
|   `-- EvaluatorTests.cpp
|-- examples/
|   |-- demo.mini
|   `-- custom.mini
|-- .gitignore
|-- CMakeLists.txt
`-- README.md
```

## Engineering decisions

| Decision | Rationale |
|---|---|
| `std::unique_ptr` | Explicit, exclusive ownership of AST nodes |
| `std::string_view` | Avoid unnecessary copies during lexical analysis |
| Virtual destructor | Safe destruction through base-class pointers |
| Recursive descent | Readable implementation closely aligned with the grammar |
| Visitor pattern | Separation of evaluation and AST representation |
| Dependency injection | Evaluator output uses an injected `std::ostream` for testability |
| Shared core library | CLI and unit tests reuse the same interpreter implementation |

## Limitations

MiniLang is intentionally a small educational language.

- Integer-only arithmetic
- Global variable scope
- Mandatory semicolons
- No functions, comments or control flow
- Integer literals must fit within the non-negative `int` range
- Integer division truncates toward zero
- No recursion-depth protection for hostile input

Statement nodes share the expression hierarchy to keep the implementation compact.

## Future improvements

- [ ] Interactive REPL
- [ ] Line and column error diagnostics
- [ ] Modulo operator
- [ ] Comparison and logical operators
- [ ] Conditional statements and loops
- [ ] Local variable scopes
- [ ] User-defined functions
- [ ] Separate expression and statement hierarchies

## Technologies

C++17 | STL | RAII | OOP | Visitor Pattern | Recursive Descent Parsing | GoogleTest | CMake | GitHub Actions

