#ifndef TEST_UTIL_H
#define TEST_UTIL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

#define ASSERT(cond) do{                        \
    if (!(cond)) {                              \
        fprintf(stderr, "FAIL: %s: %d: %s \n"   \
            , __FILE__, __LINE__, #cond);       \
        exit(1);                                \
    }                                           \
} while(0)

#define ASSERT_EQ_INT(a, b) do {                \
    long long _a = (long long)(a),              \
    _b = (long long)(b);                        \
    if (_a != _b) {                             \
        fprintf(stderr, "FAIL %s: %d: %s == %s  \
            (got %lld, expected %lld) \n",      \
        __FILE__, __LINE__, #a, #b, _a, _b);    \
        exit(1);                                \
    }                                           \
} while (0)

#define ASSERT_NULL(p) ASSERT((p) == NULL)

#define ASSERT_NOT_NULL(p) ASSERT((p) != NULL)

#endif