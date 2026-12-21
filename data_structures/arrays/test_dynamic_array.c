#include "dynamic_array.h"

#include "compare.h"
#include "test_util.h"

static int *mk(int v) { int *p = xmalloc(sizeof *p); *p = v; return p; }

static void test_push_get_pop(void) {
    DynArray *a = da_new(xfree);
    for (int i = 0; i < 100; i++) da_push(a, mk(i));
    ASSERT_EQ_INT(da_size(a), 100);
    ASSERT_EQ_INT(*(int *)da_get(a, 57), 57);
    ASSERT_NULL(da_get(a, 100));
    int *last = da_pop(a);
    ASSERT_EQ_INT(*last, 99);
    xfree(last);
    ASSERT_EQ_INT(da_size(a), 99);
    da_free(a);
}

static void test_insert_remove(void) {
    DynArray *a = da_new(xfree);
    da_push(a, mk(1));
    da_push(a, mk(3));
    ASSERT_EQ_INT(da_insert(a, 1, mk(2)), DSA_OK);
    ASSERT_EQ_INT(da_insert(a, 0, mk(0)), DSA_OK);
    int *bad = mk(9);
    ASSERT_EQ_INT(da_insert(a, 9, bad), DSA_ERR_INVALID);
    xfree(bad);
    for (int i = 0; i < 4; i++) ASSERT_EQ_INT(*(int *)da_get(a, (size_t)i), i);
    int *r = da_remove(a, 1);
    ASSERT_EQ_INT(*r, 1);
    xfree(r);
    ASSERT_EQ_INT(*(int *)da_get(a, 1), 2);
    ASSERT_EQ_INT(da_size(a), 3);
    da_free(a);
}

static void test_set_find(void) {
    DynArray *a = da_new(xfree);
    for (int i = 0; i < 10; i++) da_push(a, mk(i * 10));
    ASSERT_EQ_INT(da_set(a, 3, mk(333)), DSA_OK);
    int *spare = mk(0);
    ASSERT_EQ_INT(da_set(a, 10, spare), DSA_ERR_INVALID);
    xfree(spare);
    int key = 333;
    ASSERT_EQ_INT(da_find(a, &key, cmp_int), 3);
    key = -1;
    ASSERT_EQ_INT(da_find(a, &key, cmp_int), -1);
    da_free(a);
}

int main(void) {
    RUN(test_push_get_pop);
    RUN(test_insert_remove);
    RUN(test_set_find);
    TEST_DONE();
}