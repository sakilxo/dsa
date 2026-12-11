#ifndef ALLOC_H
#define ALLOC_H

#include <stddef.h>

void *xmalloc(size_t size);
void *xcalloc(size_t n, size_t size);
void *xrealloc(void *ptr, size_t size);
void xfree(void *ptr);

size_t dsa_alloc_count(void);   // total alloc made
size_t dsa_free_count(void);    // total frees made
long dsa_outstanding(void);     // allocs frees (0 = no leak)

#endif