# Ashia Lang

Ashia Lang is a custom programming language project implemented in C.

## Quick Start

Build from the repository root:

```sh
mkdir -p output
cc -std=c99 -Wall -Wextra -pedantic *.c -o output/main
```

The command above builds successfully on the current checkout, but the resulting binary still has runtime issues. See [Current Implementation Notes](#current-implementation-notes) before treating this as a stable runnable release.

Start the REPL:

```sh
./output/main
```

Run a source file:

```sh
./output/main path/to/file.ashia
```

Examples:

```sh
./output/main test/empty_file.ashia
printf 'print 1 + 2;\n' | ./output/main
```

## Repo Map

- `main.c`: CLI entry point, REPL, file loading, and process exit codes.
- `scanner.c` / `scanner.h`: lexical analysis, token kinds, keyword recognition, and source position tracking.
- `compiler.c` / `compiler.h`: Pratt parser, scope handling, declaration parsing, and bytecode emission.
- `chunk.c` / `chunk.h`: bytecode chunk storage, opcode definitions, line mapping, and constant tables.
- `vm.c` / `vm.h`: VM state, call frames, object interaction, native registration, and opcode execution.
- `object.c` / `object.h`: heap object types such as strings, functions, closures, classes, instances, and bound methods.
- `value.c` / `value.h`: tagged value representation and value utilities.
- `table.c` / `table.h`: hash tables used for globals, object fields, methods, and string interning.
- `memory.c` / `memory.h`: allocation, garbage collection, root marking, and heap sweeping.
- `debug.c` / `debug.h`: bytecode disassembly for debugging compiler output.
- `test/`: language behavior corpus grouped by feature.

If you are new to the codebase, start with `main.c`, then read `scanner.c`, `compiler.c`, `chunk.h`, and `vm.c` in that order.

## Documentation Index

- [Grammar Reference](docs/custom_language_grammar.md): current Ashia syntax and lexical rules, with pointers to implementation locations.
- [Architecture](docs/architecture.md): the end-to-end pipeline from source text to executed bytecode.
- [Code Map](docs/code_map.md): fast lookup table for common maintenance tasks.

## Current Implementation Notes

The current build succeeds, but `cc -std=c99 -Wall -Wextra -pedantic *.c -o output/main` reports several warning-level rough edges:

- `vm.h` declares `interpret(const Chunk *source)`, while the current implementation path treats the input as source text and passes it to `compile(const char *source)`.
- `debug.c` uses `printf()` without including `<stdio.h>`.
- `compiler.c` emits a warning around the `ClassCompiler` struct definition.
- `memory.c` calls `markCompilerRoots()` without a visible prototype in the included headers.
- `table.c` compares `table->count` against `NULL` inside `tableDelete()`.

## Working With Changes

Use these docs together:

- Start in this `README.md`.
- Jump to [Code Map](docs/code_map.md) when you need the fastest route to a file.
- Use [Grammar Reference](docs/custom_language_grammar.md) as the syntax source of truth for the current implementation.

When syntax or behavior changes, update the relevant docs and the feature tests in the same pass.
