/*
 * Compiler entry points shared with the VM and GC.
 *
 * The compiler translates source text into an ObjFunction containing the
 * top-level chunk for the script.
 */
#ifndef c_ashia_compiler_h
#define c_ashia_compiler_h

#include "object.h"
#include "vm.h"

// Compile source text into a function object for the VM to execute.
ObjFunction *compile(const char *source);

#endif
