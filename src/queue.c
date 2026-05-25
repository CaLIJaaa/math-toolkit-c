#include "../include/queue.h"

/* Очередь поверх двусвязного списка:
   enqueue - вставка в конец, dequeue - удаление из начала.
   обе операции O(1) благодаря указателю на хвост. */

Queue queue_create(void) {
    Queue q;
    q.data = dlist_create();
    return q;
}

void queue_free(Queue *q) {
    if (q == NULL) {
        return;
    }
    dlist_free(&q->data);
}

int queue_enqueue(Queue *q, int value) {
    if (q == NULL) {
        return 0;
    }
    return dlist_push_back(&q->data, value);
}

int queue_dequeue(Queue *q, int *out_value) {
    if (q == NULL) {
        return 0;
    }
    return dlist_pop_front(&q->data, out_value);
}

int queue_front(const Queue *q, int *out_value) {
    if (q == NULL || q->data.head == NULL || out_value == NULL) {
        return 0;
    }
    *out_value = q->data.head->value;
    return 1;
}

size_t queue_size(const Queue *q) {
    if (q == NULL) {
        return 0;
    }
    return q->data.size;
}

int queue_is_empty(const Queue *q) {
    if (q == NULL) {
        return 1;
    }
    return q->data.size == 0;
}
