/* # 07 · Pila, lista enlazada y cola
 *
 * Estructuras hechas de nodos en el heap, unidos por punteros (clases C-01 y
 * C-02, Guía 2). Reglas para todo el tema:
 *
 * - Si una reserva falla, la operación devuelve false y la estructura queda
 *   exactamente como estaba.
 * - Cada nodo que se saca de una estructura se libera.
 * - Las pruebas cuentan los bloques: si queda alguno sin liberar, el
 *   ejercicio aparece como [MEMORIA].
 *
 * Dibujá las cajas y las flechas antes de escribir cada función.
 *
 *     .\test.ps1 07-linked-structures
 *     .\test.ps1 07-linked-structures ej4
 */
#include <stdlib.h>
#include "exercises.h"
#include "todo.h"

/* ── Ejercicio 1 ★ ─────────────────────────────────────────────────────────
 * La pila de la clase. Stack es Node **: apunta a la variable que guarda el
 * tope, así push y pop pueden cambiar el tope.
 * - stack_create reserva esa variable, la pone en NULL y la devuelve (NULL si
 *   falla la reserva).
 * - stack_push agrega arriba. stack_pop saca el de arriba, lo deja en *out y
 *   libera el nodo; si la pila está vacía, devuelve false sin tocar *out
 *   (la versión de la clase no revisaba ese caso).
 * - stack_delete libera todos los nodos y la variable del tope. */
Stack stack_create(void) {
    TODO();
}

bool stack_push(Stack stack, int value) {
    TODO();
}

bool stack_pop(Stack stack, int *out) {
    TODO();
}

void stack_delete(Stack stack) {
    TODO();
}

/* ── Ejercicio 2 ★ ─────────────────────────────────────────────────────────
 * Lista enlazada (Guía 2). list_init la deja vacía. list_prepend agrega al
 * principio. list_len cuenta los nodos. list_find dice si `value` está. */
void list_init(List *list) {
    TODO();
}

bool list_prepend(List *list, int value) {
    TODO();
}

size_t list_len(const List *list) {
    TODO();
}

bool list_find(const List *list, int value) {
    TODO();
}

/* ── Ejercicio 3 ★★ ────────────────────────────────────────────────────────
 * list_append agrega al final (hay que llegar al último nodo, o tratar
 * aparte la lista vacía). list_print escribe "[1, 2, 3]\n", o "[]\n" si está
 * vacía. list_free libera todos los nodos y deja la lista vacía.
 * Ojo en list_free: después de free(node) no se puede leer node->next. */
bool list_append(List *list, int value) {
    TODO();
}

void list_print(FILE *out, const List *list) {
    TODO();
}

void list_free(List *list) {
    TODO();
}

/* ── Ejercicio 4 ★★ ────────────────────────────────────────────────────────
 * Eliminá la primera aparición de `value` y liberá su nodo. Devolvé true si
 * la encontraste (Guía 2: 1 si la eliminó, 0 si no). Probá en papel los
 * casos: es el primero, está en el medio, es el último, no está, lista vacía. */
bool list_delete(List *list, int value) {
    TODO();
}

/* ── Ejercicio 5 ★★ ────────────────────────────────────────────────────────
 * Cola (Guía 2). Encolar y desencolar cuestan O(1): por eso la cola guarda el
 * primero y el último.
 * - queue_dequeue saca el primero y lo devuelve; si está vacía devuelve -1,
 *   como pide la guía.
 * - queue_try_dequeue hace lo mismo, pero devuelve false si está vacía y deja
 *   el valor en *out. ¿Qué problema de queue_dequeue resuelve?
 * - Cuando sacás el último nodo, `back` también tiene que quedar en NULL. */
void queue_init(Queue *queue) {
    TODO();
}

bool queue_enqueue(Queue *queue, int value) {
    TODO();
}

int queue_dequeue(Queue *queue) {
    TODO();
}

bool queue_try_dequeue(Queue *queue, int *out) {
    TODO();
}

bool queue_is_empty(const Queue *queue) {
    TODO();
}

void queue_free(Queue *queue) {
    TODO();
}

/* ── Ejercicio 6 ★★ ────────────────────────────────────────────────────────
 * Ordená de menor a mayor (Guía 2), intercambiando los VALORES de los nodos.
 * - Selección: para cada nodo, buscá el menor desde ahí hasta el final e
 *   intercambialo con él.
 * - Burbuja: recorré intercambiando vecinos desordenados, hasta una pasada
 *   sin intercambios. */
void list_selection_sort(List *list) {
    TODO();
}

void list_bubble_sort(List *list) {
    TODO();
}

/* ── Ejercicio 7 ★★★ ───────────────────────────────────────────────────────
 * Inserción, pero ahora SIN tocar los valores ni reservar nodos: sacá cada
 * nodo de la lista original y enganchalo en su lugar en una lista ordenada
 * nueva. Con valores iguales, conservá el orden original (estable).
 * Las pruebas revisan que cada nodo siga teniendo su valor. */
void list_insertion_sort(List *list) {
    TODO();
}

/* ── Ejercicio 8 ★★★ ───────────────────────────────────────────────────────
 * Invertí la lista cambiando los `next`, sin reservar ni liberar. */
void list_reverse(List *list) {
    TODO();
}

/* Eliminá TODAS las apariciones de `value`, liberando cada nodo, y devolvé
 * cuántas eliminaste. Desafío: hacelo con un Node ** que apunte al puntero
 * que hay que cambiar (primero &list->head, después &nodo->next), así el
 * primer nodo no es un caso especial. */
size_t list_remove_all(List *list, int value) {
    TODO();
}

/* ── Ejercicio 9 ★★★ ───────────────────────────────────────────────────────
 * Mezclá dos listas ordenadas en una lista ordenada, enganchando los nodos
 * existentes (sin reservar ni liberar). Con valores iguales, primero los de
 * `a`. Al final, `a` y `b` quedan vacías: sus nodos ahora son del resultado. */
List list_merge_sorted(List *a, List *b) {
    TODO();
}
