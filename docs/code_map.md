# Ashia Lang Code Map

This is the fastest navigation page for the Ashia Lang codebase. Use it when you already know the kind of change you want to make and need the right file quickly.

For subsystem context, see [Architecture](architecture.md). For task recipes, see [Change Guide](change_guide.md). For syntax details, see [Grammar Reference](custom_language_grammar.md).

## Start Points

- Want the top-level execution path: `main.c`
- Want the syntax reference first: `docs/custom_language_grammar.md`
- Want the system overview first: `docs/architecture.md`
- Want change recipes first: `docs/change_guide.md`

## Common Goals

### Change scanner behavior

Look at:

- `scanner.h` for token definitions
- `scanner.c` for comments, whitespace, identifiers, numbers, strings, and keyword recognition

Good first functions:

- `scanToken()`
- `skipWhitespace()`
- `identifierType()`
- `number()`
- `string()`

### Change parsing precedence or expression syntax

Look at:

- `compiler.c`

Good first symbols:

- `Precedence`
- `ParseRule`
- `rules[]`
- `parsePrecedence(...)`
- `binary()`
- `unary()`
- `call()`
- `dot()`

### Change declarations or statements

Look at:

- `compiler.c`

Good first functions:

- `declaration()`
- `statement()`
- class declaration helpers
- function declaration helpers
- variable declaration helpers
- loop and branch statement handlers

### Change bytecode layout or constants

Look at:

- `chunk.h`
- `chunk.c`
- `compiler.c`
- `debug.c`
- `vm.c`

Good first symbols:

- `OpCode`
- `Chunk`
- `writeChunk(...)`
- `addConstant(...)`
- `emitByte(...)`
- `emitBytes(...)`

### Change bytecode execution

Look at:

- `vm.c`

Good first areas:

- `run()`
- function calling helpers
- property and method invocation helpers
- class and inheritance opcode cases

### Change object representation

Look at:

- `object.h`
- `object.c`
- `value.h`
- `value.c`
- `vm.c`
- `memory.c`

Good first symbols:

- `ObjType`
- `ObjFunction`
- `ObjClosure`
- `ObjClass`
- `ObjInstance`
- `ObjBoundMethod`

### Change GC behavior

Look at:

- `memory.c`
- `memory.h`
- `object.h`
- `vm.h`

Good first functions:

- `reallocate(...)`
- `markRoots()`
- `traceReferences()`
- `sweep()`
- `freeObject(...)`

### Change tables, globals, fields, or string interning

Look at:

- `table.h`
- `table.c`
- `object.c`
- `vm.c`

Good first functions:

- `tableGet(...)`
- `tableSet(...)`
- `tableDelete(...)`
- `tableFindString(...)`

### Change debug disassembly

Look at:

- `debug.h`
- `debug.c`

Good first functions:

- `disassembleChunk(...)`
- `disassembleInstruction(...)`
- `constantInstruction(...)`
- `invokeInstruction(...)`

## Practical Navigation Paths

- Syntax change: `scanner.c` -> `compiler.c` -> `chunk.h` -> `vm.c` -> `docs/custom_language_grammar.md`
- Runtime change: `vm.c` -> `object.h` / `object.c` -> `table.c` -> `memory.c`
- Opcode change: `chunk.h` -> `compiler.c` -> `debug.c` -> `vm.c`
- Debugging compiler output: `compiler.c` -> `chunk.h` -> `debug.c`

## See Also

- [README](../README.md)
- [Grammar Reference](custom_language_grammar.md)
- [Architecture](architecture.md)
