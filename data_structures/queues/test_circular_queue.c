#include "circular_queue.h"
#include "test_util.h"

static int *mk(int v) { int *p = xmalloc(sizeof *p); *p = v; return p; }

static void test_full_and_empty(void) {
    ASSERT_NULL(cq_new(0, NULL));
    CircularQueue *q = cq_new(4, xfree);
    ASSERT(cq_is_empty(q));
    for (int i = 0; i < 4; i++) ASSERT_EQ_INT(cq_enqueue(q, mk(i)), DSA_OK);
    ASSERT(cq_is_full(q));
    int *extra = mk(99);
    ASSERT_EQ_INT(cq_enqueue(q, extra), DSA_ERR_FULL);
    xfree(extra);
    ASSERT_EQ_INT(*(int *)cq_peek(q), 0);
    cq_free(q);
}

static void test_wraparound(void) {
    CircularQueue *q = cq_new(4, xfree);
    int in = 0, out = 0;
    for (int i = 0; i < 3; i++) cq_enqueue(q, mk(in++));
    for (int round = 0; round < 50; round++) {
        int *p = cq_dequeue(q);
        ASSERT_EQ_INT(*p, out++);
        xfree(p);
        ASSERT_EQ_INT(cq_enqueue(q, mk(in++)), DSA_OK);
    }
    ASSERT_EQ_INT(cq_size(q), 3);
    cq_free(q);
}

int main(void) {
    RUN(test_full_and_empty);
    RUN(test_wraparound);
    TEST_DONE();
}
