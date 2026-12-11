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