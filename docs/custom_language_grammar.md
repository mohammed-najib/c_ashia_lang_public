# Ashia Lang Grammar

This document describes the syntax that the current Ashia Lang interpreter accepts today. This file should be treated as the syntax reference for the current Ashia codebase.

For architecture, see [Architecture](architecture.md), and [Code Map](code_map.md).

## Source Of Truth

- Use this grammar as the reference for the currently implemented language surface.
- When the parser changes, update this file.
- If behavior and docs diverge, the implementation currently lives in `scanner.c`, `scanner.h`, `compiler.c`, `chunk.h`, and `vm.c`.

## Syntax Grammar

The parser consumes a sequence of tokens and compiles it into bytecode. At the top level, a program is a sequence of declarations followed by end-of-file.

```text
program        → declaration* EOF ;
```

### Declarations

```text
declaration    → classDecl
               | funDecl
               | varDecl
               | statement ;

classDecl      → "class" IDENTIFIER ( "<" IDENTIFIER )?
                 "{" function* "}" ;
funDecl        → "fun" function ;
varDecl        → "var" IDENTIFIER ( "=" expression )? ";" ;
```

Implementation pointers:

- Token kinds are defined in `scanner.h`.
- Keyword scanning lives in `scanner.c`, especially `identifierType()`.
- Declaration parsing begins in `compiler.c` at `declaration()`.
- Class, function, and variable declaration handling lives in `compiler.c`.

### Statements

```text
statement      → exprStmt
               | forStmt
               | ifStmt
               | printStmt
               | returnStmt
               | whileStmt
               | block ;

exprStmt       → expression ";" ;
forStmt        → "for" "(" ( varDecl | exprStmt | ";" )
                           expression? ";"
                           expression? ")" statement ;
ifStmt         → "if" "(" expression ")" statement
                 ( "else" statement )? ;
printStmt      → "print" expression ";" ;
returnStmt     → "return" expression? ";" ;
whileStmt      → "while" "(" expression ")" statement ;
block          → "{" declaration* "}" ;
```

Implementation pointers:

- Statement dispatch starts in `compiler.c` at `statement()`.
- Block scope management is handled in `compiler.c` by scope depth tracking and block parsing.
- Loop and branch control flow compile down to jump and loop opcodes defined in `chunk.h` and executed in `vm.c`.

### Expressions

Ashia currently uses a Pratt parser with precedence-driven parse rules. The grammar below describes the accepted expression forms as they exist in the current compiler.

```text
expression     → assignment ;

assignment     → ( call "." )? IDENTIFIER "=" assignment
               | logic_or ;

logic_or       → logic_and ( "or" logic_and )* ;
logic_and      → equality ( "and" equality )* ;
equality       → comparison ( ( "!=" | "==" ) comparison )* ;
comparison     → term ( ( ">" | ">=" | "<" | "<=" ) term )* ;
term           → factor ( ( "-" | "+" ) factor )* ;
factor         → unary ( ( "/" | "*" ) unary )* ;
unary          → ( "!" | "-" ) unary
               | call ;
call           → primary ( "(" arguments? ")" | "." IDENTIFIER )* ;
primary        → "true"
               | "false"
               | "nil"
               | "this"
               | NUMBER
               | STRING
               | IDENTIFIER
               | "(" expression ")"
               | "super" "." IDENTIFIER ;
```

Implementation pointers:

- Precedence levels are defined by the `Precedence` enum in `compiler.c`.
- Parse rule registration lives in the `rules[]` table in `compiler.c`.
- Prefix and infix behavior is implemented by parser functions such as `unary()`, `binary()`, `call()`, `dot()`, `this_()`, and `super_()` in `compiler.c`.
- Expression bytecode is emitted through helper functions such as `emitByte()`, `emitBytes()`, `emitJump()`, and `emitLoop()` in `compiler.c`.

### Utility Rules

```text
function       → IDENTIFIER "(" parameters? ")" block ;
parameters     → IDENTIFIER ( "," IDENTIFIER )* ;
arguments      → expression ( "," expression )* ;
```

Implementation pointers:

- Function compilation is orchestrated in `compiler.c` through `function()` and compiler state nesting.
- Function objects, closures, and upvalues are represented in `object.h` and `object.c`.
- Calls and method invocations are executed in `vm.c`.

## Lexical Grammar

The scanner groups source characters into tokens before parsing begins.

```text
NUMBER         → DIGIT+ ( "." DIGIT+ )? ;
STRING         → "\"" <any char except "\"">* "\"" ;
IDENTIFIER     → ALPHA ( ALPHA | DIGIT )* ;
ALPHA          → "a" ... "z" | "A" ... "Z" | "_" ;
DIGIT          → "0" ... "9" ;
```

Additional lexical notes from the current scanner:

- Whitespace includes spaces, carriage returns, tabs, and newlines.
- `//` starts a line comment that runs to the end of the line.
- Strings may span multiple lines because the scanner continues until the closing quote while updating line counts.
- Reserved words currently include `and`, `class`, `else`, `false`, `for`, `fun`, `if`, `nil`, `or`, `print`, `return`, `super`, `this`, `true`, `var`, and `while`.

Implementation pointers:

- Token type definitions are in `scanner.h`.
- Character classification, whitespace skipping, number scanning, string scanning, and keyword recognition are in `scanner.c`.

## Runtime Notes

Some syntax features are tightly coupled to runtime behavior:

- Property access and assignment depend on object, class, and instance support in `object.h`, `object.c`, and `vm.c`.
- `this` and `super` depend on class compilation rules in `compiler.c` and method dispatch in `vm.c`.
- Function calls, closures, and local capture depend on closure/upvalue support in `object.c`, `object.h`, and `vm.c`.

If you change any of those syntax forms, trace the change through parsing, bytecode emission, and opcode execution.

## See Also

- [README](../README.md)
- [Grammar Reference](custom_language_grammar.md)
- [Architecture](architecture.md)

