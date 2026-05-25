#ifndef SLIST_H
#define SLIST_H

#include <stddef.h>

/* односвязный список целых чисел */

typedef struct SListNode {
    int value;
    struct SListNode *next;
} SListNode;

typedef struct {
    SListNode *head;
    size_t size;
} SList;

SList slist_create(void);
void slist_free(SList *list);

int slist_push_front(SList *list, int value);
int slist_push_back(SList *list, int value);
int slist_pop_front(SList *list, int *out_value);

size_t slist_size(const SList *list);
int slist_get(const SList *list, size_t index, int *out_value);
int slist_find(const SList *list, int value, size_t *out_index);
int slist_remove_at(SList *list, size_t index);
int slist_reverse(SList *list);

void slist_print(const SList *list);

#endif
