#include "array_stack.h"
#include "test_util.h"

static int *mk(int v) { int *p = xmalloc(sizeof *p); *p = v; return p; }

static void test_lifo_order(void) {
    ArrayStack *s = as_new(xfree);
    ASSERT(as_is_empty(s));
    ASSERT_NULL(as_pop(s));
    ASSERT_NULL(as_peek(s));
    for (int i = 0; i < 50; i++) as_push(s, mk(i));
    ASSERT_EQ_INT(as_size(s), 50);
    ASSERT_EQ_INT(*(int *)as_peek(s), 49);
    for (int i = 49; i >= 0; i--) {
        int *p = as_pop(s);
        ASSERT_EQ_INT(*p, i);
        xfree(p);
    }
    ASSERT(as_is_empty(s));
    as_free(s);
}

static void test_free_with_items_left(void) {
    ArrayStack *s = as_new(xfree);
    for (int i = 0; i < 10; i++) as_push(s, mk(i));
    as_free(s);
}

int main(void) {
    RUN(test_lifo_order);
    RUN(test_free_with_items_left);
    TEST_DONE();
}