#ifndef STACK_H
#define STACK_H

#include <stddef.h>

#include "slist.h"

/* Стек (LIFO) на основе односвязного списка. */

typedef struct {
    SList data;
} Stack;

Stack stack_create(void);
void stack_free(Stack *s);

int stack_push(Stack *s, int value);
int stack_pop(Stack *s, int *out_value);
int stack_top(const Stack *s, int *out_value);

size_t stack_size(const Stack *s);
int stack_is_empty(const Stack *s);

#endif
