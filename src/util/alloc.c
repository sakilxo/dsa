#include "alloc.h"

#include <stdio.h>
#include <stdlib.h>

static size_t allocs = 0;
static size_t frees = 0;

static void *check(void *p) {
    if (!p) {
        fprintf(stderr, " fatal: out of memory \n");
        abort();
    }
    return p;
}

void *xmalloc(size_t size) {
    void *p = check(malloc(size ? size : 1));
    allocs++;
    return p;
}

void *xcalloc(size_t n, size_t size) {
    void *p = check(calloc( n ? n : 1, size ? size : 1));
    allocs++;
    return p;
}

void *xrealloc(void *ptr, size_t size) {
    void *p = check(realloc(ptr, size ? size : 1));
    if (!ptr) allocs++;     // realloc(NULL, n) behaves like malloc
    return p;
}

void xfree(void *ptr) {
    if (!ptr) return;
    frees++;
    free(ptr);
}

size_t dsa_alloc_count(void) {
    return allocs;
}

size_t dsa_free_count(void) {
    return frees;
}

long dsa_outstanding(void) {
    return (long)allocs - (long)frees;
}