#include "singly_ll.h"

#include "compare.h"
#include "test_util.h"

static int *mk(int v) { int *p = xmalloc(sizeof *p); *p = v; return p; }

static void expect(const SList *l, const int *vals, size_t n) {
    ASSERT_EQ_INT(sl_size(l), n);
    for (size_t i = 0; i < n; i++) ASSERT_EQ_INT(*(int *)sl_get(l, i), vals[i]);
}

static void test_push_pop(void) {
    SList *l = sl_new(xfree);
    ASSERT_NULL(sl_pop_front(l));
    sl_push_back(l, mk(2));
    sl_push_back(l, mk(3));
    sl_push_front(l, mk(1));
    int want[] = {1, 2, 3};
    expect(l, want, 3);
    int *a = sl_pop_front(l);
    int *b = sl_pop_back(l);
    ASSERT_EQ_INT(*a, 1);
    ASSERT_EQ_INT(*b, 3);
    xfree(a);
    xfree(b);
    int *c = sl_pop_back(l);
    ASSERT_EQ_INT(*c, 2);
    xfree(c);
    ASSERT_EQ_INT(sl_size(l), 0);
    sl_push_back(l, mk(7));            // list must still work after emptying
    ASSERT_EQ_INT(*(int *)sl_get(l, 0), 7);
    sl_free(l);
}

static void test_insert_remove(void) {
    SList *l = sl_new(xfree);
    sl_insert_at(l, 0, mk(1));
    sl_insert_at(l, 1, mk(4));
    sl_insert_at(l, 1, mk(2));
    sl_insert_at(l, 2, mk(3));
    int want[] = {1, 2, 3, 4};
    expect(l, want, 4);
    int *bad = mk(0);
    ASSERT_EQ_INT(sl_insert_at(l, 9, bad), DSA_ERR_INVALID);
    xfree(bad);
    int *r = sl_remove_at(l, 3);          // removes tail
    ASSERT_EQ_INT(*r, 4);
    xfree(r);
    sl_push_back(l, mk(5));               // tail must be valid
    r = sl_remove_at(l, 1);
    ASSERT_EQ_INT(*r, 2);
    xfree(r);
    int want2[] = {1, 3, 5};
    expect(l, want2, 3);
    sl_free(l);
}

static void test_find_reverse(void) {
    SList *l = sl_new(xfree);
    for (int i = 1; i <= 5; i++) sl_push_back(l, mk(i));
    int key = 4;
    ASSERT_EQ_INT(*(int *)sl_find(l, &key, cmp_int), 4);
    key = 99;
    ASSERT_NULL(sl_find(l, &key, cmp_int));
    sl_reverse(l);
    int want[] = {5, 4, 3, 2, 1};
    expect(l, want, 5);
    sl_push_back(l, mk(0));               // tail correct after reverse
    ASSERT_EQ_INT(*(int *)sl_get(l, 5), 0);
    sl_free(l);
}


int main(void) {
    RUN(test_push_pop);
    RUN(test_insert_remove);
    RUN(test_find_reverse);
    TEST_DONE();
}