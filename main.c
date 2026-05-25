#include <stdio.h>

#include "include/dlist.h"
#include "include/queue.h"
#include "include/slist.h"
#include "include/stack.h"

int main(void) {
    SList sl;
    DList dl;
    Stack st;
    Queue q;

    int value = 0;
    size_t idx = 0;

    /* ---------- односвязный список ---------- */
    printf("=== SList ===\n");
    sl = slist_create();

    slist_push_back(&sl, 10);
    slist_push_back(&sl, 20);
    slist_push_back(&sl, 30);
    slist_push_front(&sl, 5);
    printf("после push: ");
    slist_print(&sl);
    printf("size = %zu\n", slist_size(&sl));

    if (slist_get(&sl, 2, &value)) {
        printf("элемент с индексом 2: %d\n", value);
    }

    if (slist_find(&sl, 20, &idx)) {
        printf("значение 20 найдено по индексу %zu\n", idx);
    }

    slist_remove_at(&sl, 0);
    printf("после удаления головы: ");
    slist_print(&sl);

    slist_reverse(&sl);
    printf("после reverse: ");
    slist_print(&sl);

    slist_free(&sl);

    /* ---------- двусвязный список ---------- */
    printf("\n=== DList ===\n");
    dl = dlist_create();

    dlist_push_back(&dl, 1);
    dlist_push_back(&dl, 2);
    dlist_push_back(&dl, 4);
    dlist_insert_at(&dl, 2, 3);
    printf("после вставок: ");
    dlist_print(&dl);

    dlist_pop_back(&dl, &value);
    printf("pop_back вернул %d, список: ", value);
    dlist_print(&dl);

    dlist_pop_front(&dl, &value);
    printf("pop_front вернул %d, список: ", value);
    dlist_print(&dl);

    dlist_free(&dl);

    /* ---------- стек ---------- */
    printf("\n=== Stack ===\n");
    st = stack_create();

    stack_push(&st, 100);
    stack_push(&st, 200);
    stack_push(&st, 300);

    if (stack_top(&st, &value)) {
        printf("вершина стека: %d\n", value);
    }
    printf("size = %zu\n", stack_size(&st));

    while (!stack_is_empty(&st)) {
        stack_pop(&st, &value);
        printf("pop -> %d\n", value);
    }

    stack_free(&st);

    /* ---------- очередь ---------- */
    printf("\n=== Queue ===\n");
    q = queue_create();

    queue_enqueue(&q, 7);
    queue_enqueue(&q, 8);
    queue_enqueue(&q, 9);

    if (queue_front(&q, &value)) {
        printf("первый в очереди: %d\n", value);
    }

    while (!queue_is_empty(&q)) {
        queue_dequeue(&q, &value);
        printf("dequeue -> %d\n", value);
    }

    queue_free(&q);

    return 0;
}
