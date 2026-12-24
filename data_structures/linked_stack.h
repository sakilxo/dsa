#ifndef LINKED_STACK_H
#define LINKED_STACK_H

#include "common.h"

typedef struct LSNode {
    void *data;
    struct LSNode *next;
} LSNode;

typedef struct {
    LSNode *top;
    size_t size;
    free_fn free_item;
} LinkedStack;

LinkedStack *ls_new(free_fn free_item);
void ls_free(LinkedStack *s);
void ls_push(LinkedStack *s, void *item);
void *ls_pop(LinkedStack *s);           // null if empty, caller owns result
void *ls_peek(const LinkedStack *s);    // null if empty
size_t ls_size(const LinkedStack *s);
bool ls_is_empty(const LinkedStack *s);


#endif