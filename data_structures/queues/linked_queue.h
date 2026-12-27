#ifndef LINKED_QUEUE_H
#define LINKED_QUEUE_H

#include "common.h"

typedef struct LQNode {
    void *data;
    struct LQNode *next;
} LQNode;

typedef struct {
    LQNode *head;
    LQNode *tail;
    size_t size;
    free_fn free_item;
} LinkedQueue;

LinkedQueue *lq_new(free_fn free_item);
void lq_free(LinkedQueue *q);
void lq_enqueue(LinkedQueue *q, void *item);
void *lq_dequeue(LinkedQueue *q);       // null if empty, caller owns result
void *lq_peek(const LinkedQueue *q);
size_t lq_size(const LinkedQueue *q);
bool lq_is_empty(const LinkedQueue *q);

#endif