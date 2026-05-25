# list-toolkit-c

Учебная библиотека на C для работы со списочными структурами данных.

Проект сделан модульно и использует динамическую память (`malloc`/`free`).

## Модули

- `slist` — односвязный список.
- `dlist` — двусвязный список.
- `stack` — стек (LIFO) поверх односвязного списка.
- `queue` — очередь (FIFO) поверх двусвязного списка.

## Публичные функции

### include/slist.h

- `slist_create`
- `slist_free`
- `slist_push_front`
- `slist_push_back`
- `slist_pop_front`
- `slist_size`
- `slist_get`
- `slist_find`
- `slist_remove_at`
- `slist_reverse`
- `slist_print`

### include/dlist.h

- `dlist_create`
- `dlist_free`
- `dlist_push_front`
- `dlist_push_back`
- `dlist_pop_front`
- `dlist_pop_back`
- `dlist_size`
- `dlist_insert_at`
- `dlist_remove_at`
- `dlist_print`

### include/stack.h

- `stack_create`
- `stack_free`
- `stack_push`
- `stack_pop`
- `stack_top`
- `stack_size`
- `stack_is_empty`

### include/queue.h

- `queue_create`
- `queue_free`
- `queue_enqueue`
- `queue_dequeue`
- `queue_front`
- `queue_size`
- `queue_is_empty`

## Структура

```text
list-toolkit-c/
├── include/
│   ├── slist.h
│   ├── dlist.h
│   ├── stack.h
│   └── queue.h
├── src/
│   ├── slist.c
│   ├── dlist.c
│   ├── stack.c
│   └── queue.c
├── main.c
├── Makefile
└── README.md
```

## Сборка и запуск

```bash
make
make run
make clean
```
