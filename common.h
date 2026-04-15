/*
 * Shared compile-time configuration and small cross-module constants.
 *
 * Most files in the interpreter include this header to pick up the standard
 * integer/bool types and the debug feature flags used by the book-style VM.
 */
#ifndef c_ashia_common_h
#define c_ashia_common_h

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// These flags enable verbose compiler, VM, and GC diagnostics.
#define DEBUG_PRINT_CODE
#define DEBUG_TRACE_EXECUTION

#define DEBUG_STRESS_GC
#define DEBUG_LOG_GC

// UINT8_COUNT is used for fixed-size local/upvalue tables indexed by a byte.
#define UINT8_COUNT (UINT8_MAX + 1)

#endif
