#include "../include/stack.h"

/* Стек реализован поверх односвязного списка.
   push/pop делаем с головы списка - это O(1). */

Stack stack_create(void) {
    Stack s;
    s.data = slist_create();
    return s;
}

void stack_free(Stack *s) {
    if (s == NULL) {
        return;
    }
    slist_free(&s->data);
}

int stack_push(Stack *s, int value) {
    if (s == NULL) {
        return 0;
    }
    return slist_push_front(&s->data, value);
}

int stack_pop(Stack *s, int *out_value) {
    if (s == NULL) {
        return 0;
    }
    return slist_pop_front(&s->data, out_value);
}

int stack_top(const Stack *s, int *out_value) {
    if (s == NULL || s->data.head == NULL || out_value == NULL) {
        return 0;
    }
    *out_value = s->data.head->value;
    return 1;
}

size_t stack_size(const Stack *s) {
    if (s == NULL) {
        return 0;
    }
    return s->data.size;
}

int stack_is_empty(const Stack *s) {
    if (s == NULL) {
        return 1;
    }
    return s->data.size == 0;
}
