/*
 * Bytecode chunk storage and opcode definitions.
 *
 * A Chunk is the compiler/VM handshake structure: the compiler writes into it
 * and the VM reads from it instruction by instruction.
 */
#ifndef c_ashia_chunk_h
#define c_ashia_chunk_h

#include "common.h"
#include "value.h"

typedef enum
{
    // Constants and literals.
    OP_CONSTANT,
    OP_NIL,
    OP_TRUE,
    OP_FALSE,

    // Local/global variable access.
    OP_POP,
    OP_GET_LOCAL,
    OP_SET_LOCAL,
    OP_GET_GLOBAL,
    OP_DEFINE_GLOBAL,
    OP_SET_GLOBAL,
    OP_GET_UP_VALUE,
    OP_SET_UP_VALUE,

    // Property access and dispatch.
    OP_GET_PROPERTY,
    OP_SET_PROPERTY,
    OP_GET_SUPER,

    // Arithmetic and comparison.
    OP_EQUAL,
    OP_GREATER,
    OP_LESS,
    OP_ADD,
    OP_SUBTRACT,
    OP_MULTIPLY,
    OP_DIVIDE,
    OP_NOT,
    OP_NEGATE,
    OP_PRINT,

    // Control flow and calls.
    OP_JUMP,
    OP_JUMP_IF_FALSE,
    OP_LOOP,
    OP_CALL,
    OP_INVOKE,
    OP_SUPER_INVOKE,
    OP_CLOSURE,
    OP_CLOSE_UP_VALUE,
    OP_RETURN,

    // Class-related bytecode.
    OP_CLASS,
    OP_INHERIT,
    OP_METHOD,
} OpCode;

typedef struct
{
    int count;
    int capacity;
    uint8_t *code;
    int *lines;

    // constants stores literals and referenced objects used by the bytecode.
    ValueArray constants;
} Chunk;

// Chunk lifecycle helpers.
void initChunk(Chunk *chunk);
void freeChunk(Chunk *chunk);

// Append bytecode or constants while preserving source line information.
void writeChunk(Chunk *chunk, uint8_t byte, int line);
int addConstant(Chunk *chunk, Value value);

#endif
