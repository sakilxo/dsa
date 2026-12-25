#include "linked_stack.h"
#include "alloc.h"

LinkedStack *ls_new(free_fn free_item) {
    LinkedStack *s = xmalloc(sizeof *s);
    s -> top = NULL;
    s -> size = 0;
    s -> free_item = free_item;
    return s;
}

void ls_free(LinkedStack *s) {
    if (!s) return;
    while (s -> top) {
        void *item = ls_pop(s);
        if (s -> free_item) s -> free_item(item);
    }
    xfree(s);
}

void ls_push(LinkedStack *s, void *item) {
    LSNode *n = xmalloc(sizeof *n);
    n -> data = item;
    n -> next = s -> top;
    s -> top = n;
    s -> size++;
}

void *ls_pop(LinkedStack *s) {
    if (!s -> top) return NULL;
    LSNode *n = s -> top;
    void *item = n -> data;
    s -> top = n -> next;
    xfree(n);
    s -> size--;
    return item;
}

void *ls_peek(const LinkedStack *s) { return s -> top ? s -> top -> data: NULL; }
size_t ls_size(const LinkedStack *s) { return s -> size; }
bool ls_is_empty(const LinkedStack *s) { return s -> size == 0; }