/*
 * Open-addressed hash tables used for globals, object fields, class methods,
 * and interned strings.
 */
#ifndef c_ashia_table_h
#define c_ashia_table_h

#include "common.h"
#include "value.h"

typedef struct
{
    ObjString *key;
    Value value;
} Entry;

typedef struct
{
    // count tracks live keys, while capacity is the size of the entry array.
    int count;
    int capacity;
    Entry *entries;
} Table;

// Lifecycle helpers for table storage.
void initTable(Table *table);
void freeTable(Table *table);

// Lookup and mutation helpers for runtime use.
bool tableGet(Table *table, ObjString *key, Value *value);
bool tableSet(Table *table, ObjString *key, Value value);
bool tableDelete(Table *table, ObjString *key);
void tableAddAll(Table *from, Table *to);
ObjString *tableFindString(Table *table, const char *chars, int length, uint32_t hash);

// GC support for tables that own references into the heap.
void tableRemoveWhite(Table *table);
void markTable(Table *table);

#endif
