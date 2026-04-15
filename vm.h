/*
 * Virtual machine state for executing compiled Ashia bytecode.
 *
 * The VM owns the operand stack, call frames, globals, interned strings, and
 * the garbage collector's heap bookkeeping.
 */
#ifndef c_ashia_vm_h
#define c_ashia_vm_h

#include "object.h"
#include "table.h"
#include "value.h"

// The current VM uses a fixed-size call-frame stack like clox.
#define FRAMES_MAX 64
#define STACK_MAX (FRAMES_MAX * UINT8_COUNT)

typedef struct
{
    // ip points into the current closure's chunk code.
    ObjClosure *closure;
    uint8_t *ip;

    // slots is the base pointer for locals belonging to this call frame.
    Value *slots;
} CallFrame;

typedef struct
{
    CallFrame frames[FRAMES_MAX];
    int frameCount;
    Value stack[STACK_MAX];
    Value *stackTop;
    Table globals;
    Table strings;
    ObjString *initString;
    ObjUpValue *openUpValues;

    size_t bytesAllocated;
    size_t nextGC;
    Obj *objects;
    int grayCount;
    int grayCapacity;
    Obj **grayStack;
} VM;

typedef enum
{
    INTERPRET_OK,
    INTERPRET_COMPILE_ERROR,
    INTERPRET_RUNTIME_ERROR,
} InterpretResult;

extern VM vm;

// Initialize and tear down VM-wide runtime state.
void initVM();
void freeVM();

/*
 * Entry point for executing a piece of source. The current implementation
 * actually passes source text through this API even though the signature still
 * mentions Chunk; keep that mismatch in mind while refactoring.
 */
InterpretResult interpret(const Chunk *source);

// Stack helpers used by the VM and runtime support code.
void push(Value value);
Value pop();

#endif
