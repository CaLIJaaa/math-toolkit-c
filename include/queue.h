#ifndef QUEUE_H
#define QUEUE_H

#include <stddef.h>

#include "dlist.h"

/* Очередь (FIFO) на основе двусвязного списка. */

typedef struct {
    DList data;
} Queue;

Queue queue_create(void);
void queue_free(Queue *q);

int queue_enqueue(Queue *q, int value);
int queue_dequeue(Queue *q, int *out_value);
int queue_front(const Queue *q, int *out_value);

size_t queue_size(const Queue *q);
int queue_is_empty(const Queue *q);

#endif
