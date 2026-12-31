#include "circular_queue.h"
#include "alloc.h"

CircularQueue *cq_new(size_t capacity, free_fn free_item) {
    if (capacity == 0) return NULL;
    CircularQueue *q = xmalloc(sizeof *q);
    q -> data = xmalloc(capacity * sizeof *q -> data);
    q -> head = 0;
    q -> size = 0;
    q -> capacity = capacity;
    q -> free_item = free_item;
    return q;
}

void cq_free(CircularQueue *q) {
    if (!q) return;
    if (q -> free_item)
        for (size_t i = 0; i < q -> size; i++)
            q -> free_item(q -> data[(q -> head + i) % q -> capacity]);
    xfree(q -> data);
    xfree(q);
}

dsa_status cq_enqueue(CircularQueue *q, void *item) {
    if (q -> size == q -> capacity) return DSA_ERR_FULL;
    q -> data[(q -> head + q -> size) % q -> capacity] = item;
    q -> size++;
    return DSA_OK;
}

void *cq_dequeue(CircularQueue *q) {
    if (q -> size == 0) return NULL;
    void *item = q -> data[q -> head];
    q -> head = (q -> head + 1) % q -> capacity;
    q -> size--;
    return item;
}

void *cq_peek(const CircularQueue *q) { return q -> size ? q -> data[q -> head] : NULL; }

size_t cq_size(const CircularQueue *q) { return q -> size; }

bool cq_is_empty(const CircularQueue *q) { return q -> size == 0; }

bool cq_is_full(const CircularQueue *q) { return q -> size == q -> capacity; }