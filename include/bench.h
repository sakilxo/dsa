#ifndef BENCH_H
#define BENCH_H

#include <stdio.h>
#include <time.h>

static inline double bench_now(void) {
    struct timespec ts;
    timespec_get(&ts, TIME_UTC);
    return (double)ts.tv_sec + (double)ts.tv_nsec / 1e9;
}

#define BENCH(label, ...)                           \
    do {                                            \
        double _start = bench_now();                \
        __VA_ARGS__;                                \
        double _end = bench_now();                  \
        printf("%-32s %10.3f ms \n",                \
            (label), (_end - _start) * 1000.0);     \
    } while (0)
    
#endif