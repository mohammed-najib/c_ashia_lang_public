# Ashia Lang Architecture

Ashia Lang currently runs as a C bytecode interpreter. This document explains how source text moves through the system and where each major subsystem fits.

For fast file lookup, see [Code Map](code_map.md). For the current language surface, see [Grammar Reference](custom_language_grammar.md).

## Pipeline Overview

The core flow is:

```text
source text
  -> scanner
  -> parser / compiler
  -> bytecode chunk + constants
  -> virtual machine
  -> runtime values and objects
```

In the current codebase, the high-level control flow is:

1. `main.c` decides whether to run the REPL or execute a file.
2. `main.c` passes source text to `interpret(...)`.
3. `vm.c` calls `compile(...)` to turn source into an `ObjFunction`.
4. `compiler.c` scans tokens, parses declarations and expressions, and emits bytecode into a `Chunk`.
5. `vm.c` wraps the compiled function in a closure, pushes the initial call frame, and runs the bytecode loop.
6. Runtime support code in `object.c`, `table.c`, `value.c`, and `memory.c` handles objects, hash tables, strings, closures, classes, and garbage collection.

## Subsystems

### Entry Point And CLI

- `main.c` owns process startup, REPL input, file loading, and exit codes.
- This is the first place to check when changing command-line behavior or run modes.

### Frontend: Scanner And Compiler

- `scanner.h` defines token kinds and the `Token` struct.
- `scanner.c` converts characters into tokens, including comments, numbers, strings, identifiers, and keywords.
- `compiler.c` contains the parser and bytecode compiler.
- The parser is Pratt-based, driven by a precedence enum and a `rules[]` parse table.
- Scope tracking, local variables, upvalue capture, function nesting, class compilation, and statement lowering all live in `compiler.c`.

### Bytecode Representation

- `chunk.h` defines the `OpCode` enum and the `Chunk` structure.
- `chunk.c` manages bytecode arrays, line metadata, and constant storage.
- The compiler emits bytecode here, and the VM consumes it.

### Runtime And VM

- `vm.h` defines VM state, call frames, and interpreter result codes.
- `vm.c` owns the operand stack, function calling, method dispatch, native function registration, inheritance behavior, and the main instruction dispatch loop.
- This is the main place to change execution semantics for existing opcodes.

### Values, Objects, And Tables

- `value.h` and `value.c` define primitive runtime values.
- `object.h` and `object.c` define heap-allocated runtime objects: strings, functions, closures, upvalues, classes, instances, bound methods, and native functions.
- `table.h` and `table.c` provide the hash table implementation used for globals, fields, methods, and string interning.

### Memory Management

- `memory.h` and `memory.c` own allocation and garbage collection.
- The collector marks roots from the VM stack, call frames, open upvalues, globals, compiler state, and interned strings.
- If you add a new object relationship, this is one of the first places to audit.

### Debug Support

- `debug.h` and `debug.c` disassemble bytecode chunks.
- This is useful when changing opcode generation or debugging parser output under debug builds.

## Read This First

If you are onboarding yourself again after time away, this order gives the fastest mental model:

1. `main.c`
2. `scanner.h` and `scanner.c`
3. `compiler.c`
4. `chunk.h` and `chunk.c`
5. `vm.h` and `vm.c`
6. `object.h` and `object.c`
7. `memory.c`

That order follows the path of a program from text input to execution.

## How Changes Usually Flow

### Syntax Change

A syntax change usually touches:

- `scanner.h` and `scanner.c` if new tokens or keywords are involved
- `compiler.c` for parse behavior
- `chunk.h` and `compiler.c` if the feature needs new bytecode
- `vm.c` if runtime semantics change
- `docs/custom_language_grammar.md`

### Runtime Semantics Change

A runtime change usually touches:

- `vm.c` for opcode execution or dispatch rules
- `object.h` and `object.c` for runtime object shape changes
- `table.c` if method or field lookup behavior changes
- `memory.c` if new references affect garbage collection

## Known Rough Edges

The project is functional, but the current build emits warnings that signal documentation-worthy rough edges:

- The `interpret(...)` declaration in `vm.h` does not match how source text currently flows through `main.c`, `vm.c`, and `compiler.h`.
- `debug.c` is missing a direct `<stdio.h>` include despite using `printf()`.
- `compiler.c`, `memory.c`, and `table.c` each have at least one warning-level issue worth keeping in mind during refactors.

These do not block the architecture description, but they are useful context when reading the implementation.

## See Also

- [README](../README.md)
- [Grammar Reference](custom_language_grammar.md)
- [Code Map](code_map.md)
