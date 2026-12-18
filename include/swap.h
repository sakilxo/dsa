#ifndef SWAP_H
#define SWAP_H

#include <stddef.h>

#define SWAP(T, a, b)       \
    do {                    \
        T _tmp = (a);       \
        (a) = (b);          \
        (b) = _tmp;         \
    } while (0)


static inline void swap_bytes(void *a, void *b, size_t size) {
    unsigned char *p = (unsigned char *)a;
    unsigned char *q = (unsigned char *)b;
    while (size--) {
        unsigned char t = *p;
        *p++ = *q;
        *q++ = t;
    }
}

#endif