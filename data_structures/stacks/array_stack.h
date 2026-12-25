#ifndef ARRAY_STACK_H
#define ARRAY_STACK_H

#include "common.h"

typedef struct {
    void **data;
    size_t size;
    size_t capacity;
    free_fn free_item;
} ArrayStack;

ArrayStack *as_new(free_fn free_item);
void as_free(ArrayStack *s);
void as_push(ArrayStack *s, void *item);
void *as_pop(ArrayStack *s);            // null if empty, caller owns the result
void *as_peek(const ArrayStack *s);     // null if empty
size_t as_size(const ArrayStack *s);
bool as_is_empty(const ArrayStack *s);

#endif