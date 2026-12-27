#include "linked_queue.h"
#include "test_util.h"

static int *mk(int v) { int *p = xmalloc(sizeof *p); *p = v; return p; }

static void test_fifo_order(void) {
    LinkedQueue *q = lq_new(xfree);
    ASSERT(lq_is_empty(q));
    ASSERT_NULL(lq_dequeue(q));
    for (int i = 0; i < 100; i++) lq_enqueue(q, mk(i));
    ASSERT_EQ_INT(lq_size(q), 100);
    ASSERT_EQ_INT(*(int *)lq_peek(q), 0);
    for (int i = 0; i < 100; i++) {
        int *p = lq_dequeue(q);
        ASSERT_EQ_INT(*p, i);
        xfree(p);
    }
    ASSERT(lq_is_empty(q));
    lq_enqueue(q, mk(5));                 /* tail must reset after emptying */
    ASSERT_EQ_INT(*(int *)lq_peek(q), 5);
    lq_free(q);
}

int main(void) {
    RUN(test_fifo_order);
    TEST_DONE();
}
