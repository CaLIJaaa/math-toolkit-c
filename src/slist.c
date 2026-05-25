#include "../include/slist.h"

#include <stdio.h>
#include <stdlib.h>

SList slist_create(void) {
    SList list;
    list.head = NULL;
    list.size = 0;
    return list;
}

void slist_free(SList *list) {
    SListNode *cur;
    SListNode *next;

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
    list->size = 0;
}

int slist_push_front(SList *list, int value) {
    SListNode *node;

    if (list == NULL) {
        return 0;
    }

    node = (SListNode *)malloc(sizeof(SListNode));
    if (node == NULL) {
        return 0;
    }

    node->value = value;
    node->next = list->head;
    list->head = node;
    list->size++;
    return 1;
}

int slist_push_back(SList *list, int value) {
    SListNode *node;
    SListNode *cur;

    if (list == NULL) {
        return 0;
    }

    node = (SListNode *)malloc(sizeof(SListNode));
    if (node == NULL) {
        return 0;
    }
    node->value = value;
    node->next = NULL;

    /* если список пустой - просто ставим в голову */
    if (list->head == NULL) {
        list->head = node;
        list->size++;
        return 1;
    }

    cur = list->head;
    while (cur->next != NULL) {
        cur = cur->next;
    }
    cur->next = node;
    list->size++;
    return 1;
}

int slist_pop_front(SList *list, int *out_value) {
    SListNode *node;

    if (list == NULL || list->head == NULL) {
        return 0;
    }

    node = list->head;
    if (out_value != NULL) {
        *out_value = node->value;
    }

    list->head = node->next;
    free(node);
    list->size--;
    return 1;
}

size_t slist_size(const SList *list) {
    if (list == NULL) {
        return 0;
    }
    return list->size;
}

int slist_get(const SList *list, size_t index, int *out_value) {
    SListNode *cur;
    size_t i;

    if (list == NULL || out_value == NULL) {
        return 0;
    }
    if (index >= list->size) {
        return 0;
    }

    cur = list->head;
    for (i = 0; i < index; ++i) {
        cur = cur->next;
    }

    *out_value = cur->value;
    return 1;
}

int slist_find(const SList *list, int value, size_t *out_index) {
    SListNode *cur;
    size_t i = 0;

    if (list == NULL) {
        return 0;
    }

    cur = list->head;
    while (cur != NULL) {
        if (cur->value == value) {
            if (out_index != NULL) {
                *out_index = i;
            }
            return 1;
        }
        cur = cur->next;
        i++;
    }
    return 0;
}

int slist_remove_at(SList *list, size_t index) {
    SListNode *cur;
    SListNode *prev;
    size_t i;

    if (list == NULL || index >= list->size) {
        return 0;
    }

    /* удаление головы - отдельный случай */
    if (index == 0) {
        cur = list->head;
        list->head = cur->next;
        free(cur);
        list->size--;
        return 1;
    }

    prev = list->head;
    for (i = 0; i < index - 1; ++i) {
        prev = prev->next;
    }
    cur = prev->next;
    prev->next = cur->next;
    free(cur);
    list->size--;
    return 1;
}

int slist_reverse(SList *list) {
    SListNode *prev = NULL;
    SListNode *cur;
    SListNode *next;

    if (list == NULL) {
        return 0;
    }

    cur = list->head;
    while (cur != NULL) {
        next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    list->head = prev;
    return 1;
}

void slist_print(const SList *list) {
    SListNode *cur;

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
