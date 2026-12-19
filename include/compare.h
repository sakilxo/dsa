#ifndef COMPARE_H
#define COMPARE_H

#include <string.h>
#include <stddef.h>

static inline int cmp_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

static inline int cmp_int_desc(const void *a, const void *b) {
    return cmp_int(b, a);
}

static inline int cmp_long(const void *a, const void *b) {
    long x = *(const long *)a, y = *(const long *)b;
    return (x > y) - (x < y);
}

static inline int cmp_size_t(const void *a, const void *b) {
    size_t x = *(const size_t *)a, y = *(const size_t *)b;
    return (x > y) - (x < y);
}

static inline int cmp_double(const void *a, const void *b) {
    double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}

static inline int cmp_char(const void *a, const void *b) {
    char x = *(const char *)a, y = *(const char *)b;
    return (x > y) - (x < y);
}

static inline int cmp_str(const void *a, const void *b) {
    return strcmp(*(const char *const *)a, *(const char *const *)b);
}

#endif