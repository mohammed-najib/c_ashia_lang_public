/*
 * Bytecode disassembly helpers used while debugging compiler output and VM
 * execution.
 */
#ifndef c_ashia_debug_h
#define c_ashia_debug_h

#include "chunk.h"

// Print every instruction in a chunk with line information.
void disassembleChunk(Chunk *chunk, const char *name);

// Print a single instruction and return the offset of the next instruction.
int disassembleInstruction(Chunk *chunk, int offset);

#endif
