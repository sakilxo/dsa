#ifndef CIRCULAR_QUEUE_H
#define CIRCULAR_QUEUE_H

#include "common.h"

typedef struct {
    void **data;
    size_t head;
    size_t size;
    size_t capacity;
    free_fn free_item;
} CircularQueue;

CircularQueue *cp_new(size_t capacity, free_fn free_item);      // capacity must be >0
void cq_free(CircularQueue *q);
dsa_status cq_enqueue(CircularQueue *q, void *item);
void cq_dequeue(CircularQueue *q);          // null if empty, caller owns the result
void *cq_peek(const CircularQueue *q);
size_t cq_size(const CircularQueue *q);
bool cq_is_empty(const CircularQueue *q);
bool cq_is_full(const CircularQueue *q);

#endif