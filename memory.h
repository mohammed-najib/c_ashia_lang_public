/*
 * Allocation and garbage-collection utilities shared by every heap-backed
 * runtime structure.
 */
#ifndef c_ashia_memory_h
#define c_ashia_memory_h

#include "common.h"
#include "object.h"

// Convenience macros keep array growth calls readable across the codebase.
#define ALLOCATE(type, count) \
    (type *)reallocate(NULL, 0, sizeof(type) * (count))

#define FREE(type, pointer) reallocate(pointer, sizeof(type), 0)

#define GROW_CAPACITY(capacity) \
    ((capacity) < 8 ? 8 : (capacity) * 2)

#define GROW_ARRAY(type, pointer, oldCount, newCount)      \
    (type *)reallocate(pointer, sizeof(type) * (oldCount), \
                       sizeof(type) * (newCount))

#define FREE_ARRAY(type, pointer, oldCount) \
    reallocate(pointer, sizeof(type) * (oldCount), 0)

// Resize or free a heap allocation while keeping VM accounting in sync.
void *reallocate(void *pointer, size_t oldSize, size_t newSize);

// Mark helpers are used by the collector and by modules that discover roots.
void markObject(Obj *object);
void markValue(Value value);

// Run a full GC cycle or release the entire heap during shutdown.
void collectGarbage();
void freeObjects();

#endif
