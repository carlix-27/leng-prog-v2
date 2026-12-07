/* Tema 07 · Pila, lista enlazada y cola. Las consignas están en exercises.c. */
#ifndef EXERCISES_H
#define EXERCISES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

/* El nodo de la clase y de la Guía 2. */
typedef struct Node {
    int value;
    struct Node *next;
} Node;

/* La pila de la clase: un puntero al puntero al tope. Vacía: *stack == NULL. */
typedef Node **Stack;

/* Una lista: el primer nodo, o NULL si está vacía. */
typedef struct {
    Node *head;
} List;

/* Una cola: se saca por `front` y se agrega por `back`. Vacía: los dos NULL. */
typedef struct {
    Node *front;
    Node *back;
} Queue;

/* Ejercicio 1 */
Stack stack_create(void);
bool stack_push(Stack stack, int value);
bool stack_pop(Stack stack, int *out);
void stack_delete(Stack stack);

/* Ejercicio 2 */
void list_init(List *list);
bool list_prepend(List *list, int value);
size_t list_len(const List *list);
bool list_find(const List *list, int value);

/* Ejercicio 3 */
bool list_append(List *list, int value);
void list_print(FILE *out, const List *list);
void list_free(List *list);

/* Ejercicio 4 */
bool list_delete(List *list, int value);

/* Ejercicio 5 */
void queue_init(Queue *queue);
bool queue_enqueue(Queue *queue, int value);
int queue_dequeue(Queue *queue);
bool queue_try_dequeue(Queue *queue, int *out);
bool queue_is_empty(const Queue *queue);
void queue_free(Queue *queue);

/* Ejercicio 6 */
void list_selection_sort(List *list);
void list_bubble_sort(List *list);

/* Ejercicio 7 */
void list_insertion_sort(List *list);

/* Ejercicio 8 */
void list_reverse(List *list);
size_t list_remove_all(List *list, int value);

/* Ejercicio 9 */
List list_merge_sorted(List *a, List *b);

#endif
