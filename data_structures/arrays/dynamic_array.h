#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include "common.h"

typedef struct {
    void **data;
    size_t size;
    size_t capacity;
    free_fn free_elem;
} DynArray;

DynArray *da_new(free_fn free_elem);
void da_free(DynArray *a);

dsa_status da_push(DynArray *a, void *item);
void *da_pop(DynArray *a);          // null if empty caller owns result
void *da_get(const DynArray *a, size_t i);      // null if out of range

dsa_status da_set(DynArray *a, size_t i, void *item);       // frees the old item

dsa_status da_insert(DynArray *a, size_t i, void *item);
void *da_remove(DynArray *a, size_t i);         // null if out of rang, caller owns
long da_find(const DynArray *a, const void *key, cmp_fn cmp);   // index or -1
size_t da_size(const DynArray *a);

#endif