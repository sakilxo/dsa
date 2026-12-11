#ifndef COMMON_H
#define COMMON_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define ARRAY_LEN(a) (sizeof(a) / sizeof((a)[0]))

typedef int (*cmp_fn)(const void *a, const void *b);
typedef void (*free_fn)(void *data);
typedef void (*print_fn)(const void *data);

typedef enum{
    DSA_OK = 0,
    DSA_ERR_NOMEM = -1,
    DSA_ERR_EMPTY = -2,
    DSA_ERR_FULL = -3,
    DSA_ERR_NOT_FOUND = -4,
    DSA_ERR_INVALID = -5
} dsa_status;

#endif