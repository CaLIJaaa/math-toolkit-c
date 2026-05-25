#ifndef DLIST_H
#define DLIST_H

#include <stddef.h>

/* двусвязный список целых чисел */

typedef struct DListNode {
    int value;
    struct DListNode *prev;
    struct DListNode *next;
} DListNode;

typedef struct {
    DListNode *head;
    DListNode *tail;
    size_t size;
} DList;

DList dlist_create(void);
void dlist_free(DList *list);

int dlist_push_front(DList *list, int value);
int dlist_push_back(DList *list, int value);
int dlist_pop_front(DList *list, int *out_value);
int dlist_pop_back(DList *list, int *out_value);

size_t dlist_size(const DList *list);
int dlist_insert_at(DList *list, size_t index, int value);
int dlist_remove_at(DList *list, size_t index);

void dlist_print(const DList *list);

#endif
