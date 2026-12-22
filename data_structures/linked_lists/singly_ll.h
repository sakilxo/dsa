#ifndef SINGLY_LL_H
#define SINGLY_LL_H

#include "common.h"

typedef struct SNode {
    void *data;
    struct SNode *next;
} SNode;

typedef struct {
    SNode *head;
    SNode *tail;
    size_t size;
    free_fn free_data;
} SList;

SList *sl_new(free_fn free_data);
void sl_free(SList *l);
void sl_push_front(SList *l, void *data);
void sl_push_back(SList *l, void *data);
void *sl_pop_front(SList *l);       // null if empty, caller own result
void *sl_pop_back(SList *l);
dsa_status sl_insert_at(SList *l, size_t i, void *data);
void *sl_remove_at(SList *l, size_t i);     // null if out of range, caller owns
void *sl_get(const SList *l, size_t i);
void *sl_find(const SList *l, const void *key, cmp_fn cmp);
void sl_reverse(SList *l);
size_t sl_size(const SList *l);

#endif