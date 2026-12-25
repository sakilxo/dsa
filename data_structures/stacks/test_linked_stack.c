#include "linked_stack.h"
#include "test_util.h"

#include <string.h>

static int *mk(int v) { int *p = xmalloc(sizeof *p); *p = v; return p; }

static void test_lifo_order(void) {
    LinkedStack *s = ls_new(xfree);
    ASSERT(ls_is_empty(s));
    ASSERT_NULL(ls_pop(s));
    for (int i = 0; i < 50; i++) ls_push(s, mk(i));
    ASSERT_EQ_INT(ls_size(s), 50);
    ASSERT_EQ_INT(*(int *)ls_peek(s), 49);
    for (int i = 49; i >= 0; i--) {
        int *p = ls_pop(s);
        ASSERT_EQ_INT(*p, i);
        xfree(p);
    }
    ASSERT(ls_is_empty(s));
    ls_free(s);
}

static bool balanced(const char *str) {
    LinkedStack *s = ls_new(NULL);
    bool ok = true;
    for (const char *c = str; *c && ok; c++) {
        if (strchr("([{", *c)) ls_push(s, (void *)c);
        else if (strchr(")]}", *c)) {
            const char *open = ls_pop(s);
            ok = open && ((*open == '(' && *c == ')') || (*open == '[' && *c == ']') ||
                          (*open == '{' && *c == '}'));
        }
    }
    ok = ok && ls_is_empty(s);
    ls_free(s);
    return ok;
}

static void test_brackets(void) {
    ASSERT(balanced("{[()]}"));
    ASSERT(balanced("a(b)c[d]"));
    ASSERT(!balanced("([)]"));
    ASSERT(!balanced("(("));
    ASSERT(!balanced(")"));
}

int main(void) {
    RUN(test_lifo_order);
    RUN(test_brackets);
    TEST_DONE();
}
