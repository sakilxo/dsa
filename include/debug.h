#ifndef DEBUG_H
#define DEBUG_H

#include <stdio.h>
#include <stddef.h>

#ifdef DEBUG
#define DEBUG_PRINT(...)                                               \
    do {                                                               \
        fprintf(stderr, "[DEBUG %s:%d] ", __FILE__, __LINE__);         \
        fprintf(stderr, __VA_ARGS__);                                  \
        fputc('\n', stderr);                                           \
    } while (0)
#else
#define DEBUG_PRINT(...) ((void)0)
#endif

static inline void print_int_array(const int *a, size_t n) {
    printf("[");
    for (size_t i = 0; i < n; i++)
        printf("%d%s", a[i], i + 1 < n ? ", " : "");
    printf("] \n");
}

#endif
