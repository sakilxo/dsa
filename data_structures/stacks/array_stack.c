#include "array_stack.h"
#include "alloc.h"

#define AS_INITIAL_CAPACITY 8

ArrayStack *as_new(free_fn free_item) {
    ArrayStack *s = xmalloc(sizeof *s);
    s -> data = xmalloc(AS_INITIAL_CAPACITY * sizeof *s -> data);
    s -> size = 0;
    s -> capacity = AS_INITIAL_CAPACITY;
    s -> free_item = free_item;
    return s;
}

void as_free(ArrayStack *s) {
    if (!s) return;
    if (s -> free_item)
        for (size_t i = 0; i < s -> size; i++) s -> free_item(s -> data[i]);
    xfree(s -> data);
    xfree(s);
}

void as_push(ArrayStack *s, void *item) {
    if (s -> size == s -> capacity) {
        s -> capacity *= 2;
        s -> data = xrealloc(s -> data, s -> capacity * sizeof *s -> data);
    }
    s -> data[s -> size++] = item;
}

void *as_pop(ArrayStack *s) { return s -> size ? s -> data[--s -> size] : NULL; }

void *as_peek(const ArrayStack *s) { return s -> size ? s -> data[s -> size - 1] : NULL; }

size_t as_size(const ArrayStack *s) { return s -> size; }\

bool as_is_empty(const ArrayStack *s) { return s -> size == 0; }