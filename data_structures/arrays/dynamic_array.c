#include "dynamic_array.h"
#include "alloc.h"

#include <string.h>

#define DA_INITIAL_CAPACITY 8

DynArray *da_new(free_fn free_elem) {
    DynArray *a = xmalloc(sizeof *a);
    a -> data = xmalloc(DA_INITIAL_CAPACITY * sizeof *a -> data);
    a -> size = 0;
    a -> capacity = DA_INITIAL_CAPACITY;
    a -> free_elem = free_elem;
    return a;
}

void da_free(DynArray *a) {
    if (!a) return;
    if (a -> free_elem)
        for (size_t i = 0; i < a -> size; i++) a -> free_elem( a -> data[i]);
    xfree(a -> data);
    xfree(a);
}

static void ensure_room(DynArray *a) {
    if (a -> size == a -> capacity) {
        a -> capacity *= 2;
        a -> data = xrealloc( a -> data, a -> capacity * sizeof *a -> data);
    }
}

dsa_status da_push(DynArray *a, void *item) {
    ensure_room(a);
    a -> data[a -> size++] = item;
    return DSA_OK;
}

void *da_pop(DynArray *a) {
    if (a -> size == 0) return NULL;
    return a -> data[--a -> size];
}

void *da_get(const DynArray *a, size_t i) {
    return i < a -> size ? a -> data[i] : NULL;
}

dsa_status da_set(DynArray *a, size_t i, void *item) {
    if (i >= a -> size) return DSA_ERR_INVALID;
    if (a -> free_elem) a -> free_elem(a -> data[i]);
    a -> data[i] = item;
    return DSA_OK;
}

dsa_status da_insert(DynArray *a, size_t i, void *item) {
    if (i > a -> size) return DSA_ERR_INVALID;
    ensure_room(a);
    memmove(&a -> data[i + 1], &a -> data[i], (a -> size - i) * sizeof *a -> data);
    a -> data[i] = item;
    a -> size++;
    return DSA_OK;
}

void *da_remove(DynArray *a, size_t i) {
    if (i >= a -> size) return NULL;
    void *item = a -> data[i];
    memmove(&a -> data[i], &a -> data[i + 1], (a -> size - i - 1) * sizeof *a -> data);
    a -> size--;
    return item;
}

long da_find(const DynArray *a, const void *key, cmp_fn cmp) {
    for (size_t i = 0; i < a -> size; i++)
        if (cmp(a -> data[i], key) == 0) return (long)i;
    return -1;
}

size_t da_size(const DynArray *a) { return a -> size; }