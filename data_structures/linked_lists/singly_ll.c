#include "singly_ll.h"
#include "alloc.h"

SList *sl_new(free_fn free_data) {
    SList *l = xmalloc(sizeof *l);
    l -> head = l -> tail = NULL;
    l -> size = 0;
    l -> free_data = free_data;
    return l;
}

void sl_free(SList *l) {
    if (!l) return;
    SNode *n = l -> head;
    while (n) {
        SNode *next = n -> next;
        if (l -> free_data) l -> free_data(n -> data);
        xfree(n);
        n = next;
    }
    xfree(l);
}

static SNode *new_node(void *data) {
    SNode *n = xmalloc(sizeof *n);
    n -> data = data;
    n -> next = NULL;
    return n;
}

void sl_push_front(SList *l, void *data) {
    SNode *n = new_node(data);
    if (l -> tail) l -> tail -> next = n;
    else l -> head = n;
    l -> tail = n;
    l -> size++;
}

void *sl_pop_front(SList *l) {
    if (!l -> head) return NULL;
    SNode *n = l -> head;
    void *data = n -> data;
    l -> head = n -> next;
    if (!l -> head) l -> tail = NULL;
    xfree(n);
    l -> size--;
    return data;
}

void *sl_pop_back(SList *l) {
    if (!l -> head) return NULL;
    if (l -> head == l -> tail) return sl_pop_front(l);
    SNode *prev = l -> head;
    while (prev -> next != l -> tail) prev = prev -> next;
    void *data = l -> tail -> data;
    xfree(l -> tail);
    prev -> next = NULL;
    l -> tail = prev;
    l -> size--;
    return data;
}

dsa_status sl_insert_at(SList *l, size_t i, void *data) {
    if (i > l -> size) return DSA_ERR_INVALID;
    if (i == 0) {sl_push_front(l, data); return DSA_OK; }
    if (i == l -> size) {sl_push_back(l, data); return DSA_OK; }
    SNode *prev = l -> head;
    for (size_t k = 0; k + 1 < i; k++) prev = prev -> next;
    SNode *n = new_node(data);
    n -> next = prev -> next;
    prev -> next = n;
    l -> size++;
    return DSA_OK;
}

void *sl_remove_at(SList *l, size_t i) {
    if (i >= l -> size) return NULL;
    if (i == 0) return sl_pop_front(l);
    SNode *prev = l -> head;
    for (size_t k = 0; k + 1 < i; k++) prev = prev -> next;
    SNode *target = prev -> next;
    prev -> next = target -> next;
    if (target == l -> tail) l -> tail = prev;
    void *data = target -> data;
    xfree(target);
    l -> size--;
    return data;
}

void *sl_get(const SList *l, size_t i) {
    if (i >= l -> size) return NULL;
    SNode *n = l -> head;
    for (size_t k = 0; k < i; k++) n = n -> next;
    return n -> data;
}

void *sl_find(const SList *l, const void *key, cmp_fn cmp) {
    for (SNode *n = l -> head; n; n = n -> next)
        if (cmp(n -> data, key) == 0) return n -> data;
    return NULL;
}

void sl_reverse(SList *l) {
    SNode *prev = NULL, *cur = l -> head;
    l -> tail = l -> head;
    while (cur) {
        SNode *next = cur -> next;
        cur -> next = prev;
        prev = cur;
        cur = next;
    }
    l -> head = prev;
}

size_t sl_size(const SList *l) { return l -> size; }