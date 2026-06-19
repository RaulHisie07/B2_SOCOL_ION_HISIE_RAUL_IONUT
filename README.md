# Custom Language Compiler / Interpreter

Mini compiler/interpreter for a custom programming language, built with C++, Flex, and Bison.

## Features

- Lexical analysis using Flex
- Syntax parsing using Bison
- AST construction and expression evaluation
- Symbol table management with nested scopes
- Semantic checks for assignments, function calls, type compatibility, and class member access
- Support for variables, functions, classes, objects, arithmetic expressions, boolean expressions, loops, and conditional blocks

## Build and Run

```bash
./compile.sh
```

The script generates the lexer/parser files, builds the executable, and runs it with `input.txt` if the file exists.
