/* Solución de referencia del tema 07 · Pila, lista enlazada y cola. */
#include <stdlib.h>
#include "../exercises.h"

static Node *new_node(int value, Node *next) {
    Node *node = malloc(sizeof *node);
    if (node == NULL) return NULL;
    node->value = value;
    node->next = next;
    return node;
}

/* ── Ejercicio 1 ── */

Stack stack_create(void) {
    Stack stack = malloc(sizeof *stack);
    if (stack == NULL) return NULL;
    *stack = NULL;
    return stack;
}

bool stack_push(Stack stack, int value) {
    Node *node = new_node(value, *stack);
    if (node == NULL) return false;
    *stack = node;
    return true;
}

bool stack_pop(Stack stack, int *out) {
    Node *top = *stack;
    if (top == NULL) return false;
    *out = top->value;
    *stack = top->next;
    free(top);
    return true;
}

void stack_delete(Stack stack) {
    Node *node = *stack;
    while (node != NULL) {
        Node *next = node->next;
        free(node);
        node = next;
    }
    free(stack);
}

/* ── Ejercicio 2 ── */

void list_init(List *list) {
    list->head = NULL;
}

bool list_prepend(List *list, int value) {
    Node *node = new_node(value, list->head);
    if (node == NULL) return false;
    list->head = node;
    return true;
}

size_t list_len(const List *list) {
    size_t length = 0;
    for (const Node *node = list->head; node != NULL; node = node->next) length++;
    return length;
}

bool list_find(const List *list, int value) {
    for (const Node *node = list->head; node != NULL; node = node->next)
        if (node->value == value) return true;
    return false;
}

/* ── Ejercicio 3 ── */

/* `link` apunta al puntero que hay que completar: al principio &list->head y
 * después el `next` del último nodo. Así la lista vacía no es un caso aparte. */
bool list_append(List *list, int value) {
    Node *node = new_node(value, NULL);
    if (node == NULL) return false;
    Node **link = &list->head;
    while (*link != NULL) link = &(*link)->next;
    *link = node;
    return true;
}

void list_print(FILE *out, const List *list) {
    fputc('[', out);
    for (const Node *node = list->head; node != NULL; node = node->next)
        fprintf(out, node == list->head ? "%d" : ", %d", node->value);
    fputs("]\n", out);
}

/* Se guarda `next` ANTES de liberar: después de free(node), leer node->next
 * es usar memoria liberada. */
void list_free(List *list) {
    Node *node = list->head;
    while (node != NULL) {
        Node *next = node->next;
        free(node);
        node = next;
    }
    list->head = NULL;
}

/* ── Ejercicio 4 ── */

bool list_delete(List *list, int value) {
    for (Node **link = &list->head; *link != NULL; link = &(*link)->next) {
        if ((*link)->value == value) {
            Node *dead = *link;
            *link = dead->next;
            free(dead);
            return true;
        }
    }
    return false;
}

/* ── Ejercicio 5 ── */

void queue_init(Queue *queue) {
    queue->front = queue->back = NULL;
}

bool queue_enqueue(Queue *queue, int value) {
    Node *node = new_node(value, NULL);
    if (node == NULL) return false;
    if (queue->back == NULL)
        queue->front = node;
    else
        queue->back->next = node;
    queue->back = node;
    return true;
}

/* queue_dequeue no puede distinguir "estaba vacía" de "el primero era -1".
 * queue_try_dequeue separa el éxito (el bool) del dato (*out). */
bool queue_try_dequeue(Queue *queue, int *out) {
    Node *first = queue->front;
    if (first == NULL) return false;
    *out = first->value;
    queue->front = first->next;
    if (queue->front == NULL) queue->back = NULL;
    free(first);
    return true;
}

int queue_dequeue(Queue *queue) {
    int value;
    return queue_try_dequeue(queue, &value) ? value : -1;
}

bool queue_is_empty(const Queue *queue) {
    return queue->front == NULL;
}

void queue_free(Queue *queue) {
    int ignored;
    while (queue_try_dequeue(queue, &ignored)) {
    }
}

/* ── Ejercicio 6 ── */

static void swap_values(Node *a, Node *b) {
    int tmp = a->value;
    a->value = b->value;
    b->value = tmp;
}

void list_selection_sort(List *list) {
    for (Node *start = list->head; start != NULL; start = start->next) {
        Node *min = start;
        for (Node *node = start->next; node != NULL; node = node->next)
            if (node->value < min->value) min = node;
        swap_values(start, min);
    }
}

void list_bubble_sort(List *list) {
    bool swapped = true;
    while (swapped) {
        swapped = false;
        for (Node *node = list->head; node != NULL && node->next != NULL; node = node->next) {
            if (node->value > node->next->value) {
                swap_values(node, node->next);
                swapped = true;
            }
        }
    }
}

/* ── Ejercicio 7 ── */

/* Se busca el lugar con `<=`: el nodo nuevo queda DESPUÉS de los iguales que
 * ya estaban, y eso hace al orden estable. */
void list_insertion_sort(List *list) {
    Node *sorted = NULL;
    Node *pending = list->head;
    while (pending != NULL) {
        Node *node = pending;
        pending = pending->next;
        Node **link = &sorted;
        while (*link != NULL && (*link)->value <= node->value) link = &(*link)->next;
        node->next = *link;
        *link = node;
    }
    list->head = sorted;
}

/* ── Ejercicio 8 ── */

void list_reverse(List *list) {
    Node *previous = NULL, *node = list->head;
    while (node != NULL) {
        Node *next = node->next;
        node->next = previous;
        previous = node;
        node = next;
    }
    list->head = previous;
}

size_t list_remove_all(List *list, int value) {
    size_t removed = 0;
    Node **link = &list->head;
    while (*link != NULL) {
        if ((*link)->value == value) {
            Node *dead = *link;
            *link = dead->next; /* no se avanza: *link ya es el siguiente */
            free(dead);
            removed++;
        } else {
            link = &(*link)->next;
        }
    }
    return removed;
}

/* ── Ejercicio 9 ── */

List list_merge_sorted(List *a, List *b) {
    List result = {NULL};
    Node **tail = &result.head;
    Node *x = a->head, *y = b->head;
    while (x != NULL && y != NULL) {
        if (x->value <= y->value) {
            *tail = x;
            x = x->next;
        } else {
            *tail = y;
            y = y->next;
        }
        tail = &(*tail)->next;
    }
    *tail = x != NULL ? x : y;
    a->head = b->head = NULL;
    return result;
}
