# MiniLang
A small C++17 tree-walking interpreter for learning modern C++, parsing and the Visitor pattern.

## Build and run
Requires CMake 3.16+, a C++17 compiler and Git (for fetching GoogleTest if not installed).

```sh
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
./build/minilang examples/demo.mini
./build/minilang --ast examples/demo.mini
```
On Windows with Visual Studio use `build/Debug/minilang.exe`. Without a file, the CLI reads stdin until EOF. For an offline core-only build use `-DBUILD_TESTING=OFF` at configuration.

## Language
Integer arithmetic, unary minus, parentheses, global variables, declarations, reassignment, print and expression statements. Semicolons are mandatory. Division truncates toward zero. Expression statements discard their result. Duplicate declarations and undefined variables are errors. No comments, floats, functions or control flow. Integer literals must fit in a positive `int` range (zero included); negative values are formed by unary minus. Arithmetic is checked for overflow on conventional 32-bit int platforms. Errors stop execution; previous output is not rolled back.

```text
program    := statement* EOF
statement  := 'let' IDENT '=' expression ';'
            | IDENT '=' expression ';'
            | 'print' '(' expression ')' ';'
            | expression ';'
expression := term (('+' | '-') term)*
term       := unary (('*' | '/') unary)*
unary      := '-' unary | primary
primary    := NUMBER | IDENT | '(' expression ')'
```

## Architecture
`source -> Lexer -> vector<Token> -> Parser -> Program (AST) -> Evaluator or AstPrinter`

1. Lexer borrows source via string_view; tokens own their lexemes. Offsets are zero-based byte offsets.
2. Expr is abstract with a virtual destructor. Each concrete node owns its children through unique_ptr. Program owns the roots. For simplicity statement nodes also derive from Expr.
3. Parser uses recursive descent; separate precedence functions and loops produce left-associative binary operators. Syntax errors throw exceptions.
4. Each node's accept calls the corresponding overloaded visitor method. This double dispatch lets two visitors operate on the same tree. Evaluator stores variables in an unordered_map and writes to an injected ostream. AstPrinter emits prefix notation. Adding an operation is easy; adding a node requires updating every visitor.
5. GoogleTest covers tokens, AST shape, execution and errors. CMake shares the core library between CLI and tests. GitHub Actions builds and tests on three operating systems when pushed to GitHub.

## Example
`examples/demo.mini` prints 25, 7 and 35 on separate lines. `--ast` prints the tree without executing it.

## Learning exercises
Explain why string_view can dangle, why the base destructor is virtual, why unique_ptr is preferable to shared_ptr here, how precedence and associativity differ, and how visitor dispatch works. Try adding modulo, source line/column diagnostics, or a separate statement hierarchy. This educational implementation does not limit recursion depth for hostile inputs.
