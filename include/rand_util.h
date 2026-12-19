#ifndef RAND_UTIL_H
#define RAND_UTIL_H

#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

static inline void rand_seed(unsigned seed) {
    srand(seed ? seed : (unsigned)time(NULL));
}

static inline int rand_range(int lo, int hi) {
    return lo + rand() % (hi - lo + 1);
}

static inline void fill_random(int *a, size_t n, int lo, int hi) {
    for (size_t i = 0; i < n; i++)
        a[i] = rand_range(lo, hi);
}

static inline void fill_sorted(int *a, size_t n) {
    for (size_t i = 0; i < n; i++) 
        a[i] = (int)i;
}

static inline void fill_reversed(int *a, size_t n) {
    for (size_t i = 0; i < n; i++)
        a[i] = (int)(n - i);
}

static inline void fill_nearly_sorted(int *a, size_t n, size_t swaps) {
    fill_sorted(a, n);
    if (n < 2) return;
    for (size_t s = 0; s < swaps; s++) {
        size_t i = (size_t)rand() % n, j = (size_t)rand() % n;
        int t = a[i]; a[i] = a[j]; a[j] = t;
    }
}

static inline bool is_sorted_int(const int *a, size_t n) {
    for (size_t i = 1; i < n; i++)
        if (a[i - 1] > a[i]) return false;
    return true;
}


#endif