#include "../include/dlist.h"

#include <stdio.h>
#include <stdlib.h>

DList dlist_create(void) {
    DList list;
    list.head = NULL;
    list.tail = NULL;
    list.size = 0;
    return list;
}

void dlist_free(DList *list) {
    DListNode *cur;
    DListNode *next;

    if (list == NULL) {
        return;
    }

    cur = list->head;
    while (cur != NULL) {
        next = cur->next;
        free(cur);
        cur = next;
    }

    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}

int dlist_push_front(DList *list, int value) {
    DListNode *node;

    if (list == NULL) {
        return 0;
    }

    node = (DListNode *)malloc(sizeof(DListNode));
    if (node == NULL) {
        return 0;
    }
    node->value = value;
    node->prev = NULL;
    node->next = list->head;

    if (list->head != NULL) {
        list->head->prev = node;
    } else {
        /* список был пустой, значит и хвост = новый узел */
        list->tail = node;
    }
    list->head = node;
    list->size++;
    return 1;
}

int dlist_push_back(DList *list, int value) {
    DListNode *node;

    if (list == NULL) {
        return 0;
    }

    node = (DListNode *)malloc(sizeof(DListNode));
    if (node == NULL) {
        return 0;
    }
    node->value = value;
    node->prev = list->tail;
    node->next = NULL;

    if (list->tail != NULL) {
        list->tail->next = node;
    } else {
        list->head = node;
    }
    list->tail = node;
    list->size++;
    return 1;
}

int dlist_pop_front(DList *list, int *out_value) {
    DListNode *node;

    if (list == NULL || list->head == NULL) {
        return 0;
    }

    node = list->head;
    if (out_value != NULL) {
        *out_value = node->value;
    }

    list->head = node->next;
    if (list->head != NULL) {
        list->head->prev = NULL;
    } else {
        list->tail = NULL;
    }

    free(node);
    list->size--;
    return 1;
}

int dlist_pop_back(DList *list, int *out_value) {
    DListNode *node;

    if (list == NULL || list->tail == NULL) {
        return 0;
    }

    node = list->tail;
    if (out_value != NULL) {
        *out_value = node->value;
    }

    list->tail = node->prev;
    if (list->tail != NULL) {
        list->tail->next = NULL;
    } else {
        list->head = NULL;
    }

    free(node);
    list->size--;
    return 1;
}

size_t dlist_size(const DList *list) {
    if (list == NULL) {
        return 0;
    }
    return list->size;
}

int dlist_insert_at(DList *list, size_t index, int value) {
    DListNode *node;
    DListNode *cur;
    size_t i;

    if (list == NULL) {
        return 0;
    }
    if (index > list->size) {
        return 0;
    }

    /* вставка в начало или конец - переиспользуем готовые функции */
    if (index == 0) {
        return dlist_push_front(list, value);
    }
    if (index == list->size) {
        return dlist_push_back(list, value);
    }

    /* идём до узла, перед которым нужно вставить */
    cur = list->head;
    for (i = 0; i < index; ++i) {
        cur = cur->next;
    }

    node = (DListNode *)malloc(sizeof(DListNode));
    if (node == NULL) {
        return 0;
    }
    node->value = value;
    node->prev = cur->prev;
    node->next = cur;

    cur->prev->next = node;
    cur->prev = node;
    list->size++;
    return 1;
}

int dlist_remove_at(DList *list, size_t index) {
    DListNode *cur;
    size_t i;

    if (list == NULL || index >= list->size) {
        return 0;
    }

    if (index == 0) {
        return dlist_pop_front(list, NULL);
    }
    if (index == list->size - 1) {
        return dlist_pop_back(list, NULL);
    }

    cur = list->head;
    for (i = 0; i < index; ++i) {
        cur = cur->next;
    }

    cur->prev->next = cur->next;
    cur->next->prev = cur->prev;
    free(cur);
    list->size--;
    return 1;
}

void dlist_print(const DList *list) {
    DListNode *cur;

    if (list == NULL) {
        printf("(null)\n");
        return;
    }

    printf("[");
    cur = list->head;
    while (cur != NULL) {
        printf("%d", cur->value);
        if (cur->next != NULL) {
            printf(", ");
        }
        cur = cur->next;
    }
    printf("]\n");
}
