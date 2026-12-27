#include "linked_queue.h"
#include "alloc.h"

LinkedQueue *lq_new(free_fn free_item) {
    LinkedQueue *q = xmalloc(sizeof *q);
    q -> head = q -> tail = NULL;
    q -> size = 0;
    q -> free_item = free_item;
    return q;
}

void lq_free(LinkedQueue *q) {
    if (!q) return;
    while (q -> head) {
        void *item = lq_dequeue(q);
        if (q -> free_item) q -> free_item(item);
    }
    xfree(q);
}

void lq_enqueue(LinkedQueue *q, void *item) {
    LQNode *n = xmalloc(sizeof *n);
    n -> data = item;
    n -> next = NULL;
    if (q -> tail) q -> tail -> next = n;
    else q -> head = n;
    q -> tail = n;
    q -> size++;
}

void *lq_dequeue(LinkedQueue *q) {
    if (!q -> head) return NULL;
    LQNode *n = q -> head;
    void *item = n -> data;
    q -> head = n -> next;
    if (!q -> head) q -> tail = NULL;
    xfree(n);
    q -> size--;
    return item;
}

void *lq_peek(const LinkedQueue *q) { return q -> head ? q -> head -> data : NULL; }

size_t lq_size(const LinkedQueue *q) { return q -> size; }

bool lq_is_empty(const LinkedQueue *q) { return q -> size == 0; }