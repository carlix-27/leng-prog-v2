/* # 08 · Errores de memoria (Guía 3)
 *
 * En este tema no hay TODO(): cada función YA ESTÁ ESCRITA y tiene un error
 * de memoria, el mismo que alguna de las funciones bad1 ... bad20 de la
 * Guía 3. Para cada una:
 *
 *   1. Encontrá el error leyendo el código (antes de correr las pruebas).
 *   2. Escribí en un comentario qué pasa y cómo se llama el problema.
 *   3. Arreglalo sin cambiar la firma.
 *
 * Al principio las pruebas fallan, y muchas terminan en [ERROR] con un
 * reporte de AddressSanitizer: aprendé a leerlo. La primera línea dice el
 * tipo de error (heap-buffer-overflow, heap-use-after-free, double-free...)
 * y la pila de llamadas dice en qué línea de exercises.c ocurrió.
 *
 * Cuidado: que una prueba pase no prueba que el código esté bien. Muchos de
 * estos errores no se notan sin el sanitizer.
 *
 *     .\test.ps1 08-memory-errors
 *     .\test.ps1 08-memory-errors ej4
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "exercises.h"

/* ── Ejercicio 1 ★ ─────────────────────────────────────────────────────────
 * Copia `src` en `dst`, que tiene lugar para `size` bytes (size >= 1). Si no
 * entra, copia los primeros size - 1 caracteres. Siempre termina en '\0'.
 * (bad1) */
void copy_into(char *dst, size_t size, const char *src) {
    strcpy(dst, src);
}

/* ── Ejercicio 2 ★ ─────────────────────────────────────────────────────────
 * Una copia nueva de `s`. Quien llama la libera. (Clave del repaso, C5 a) */
char *duplicate(const char *s) {
    char *copy = malloc(strlen(s));
    if (copy == NULL) return NULL;
    strcpy(copy, s);
    return copy;
}

/* Un arreglo nuevo de n enteros iguales a `value`. Quien llama lo libera.
 * (bad2) */
int *filled(size_t n, int value) {
    int *a = malloc(n * sizeof *a);
    if (a == NULL) return NULL;
    for (size_t i = 0; i <= n; i++) a[i] = value;
    return a;
}

/* ── Ejercicio 3 ★ ─────────────────────────────────────────────────────────
 * Las iniciales como cadena: make_initials("Ada", "Lovelace", out) deja "AL"
 * en out, que tiene lugar para 3 bytes. (bad3) */
void make_initials(const char *first, const char *last, char out[3]) {
    out[0] = first[0];
    out[1] = last[0];
}

/* ── Ejercicio 4 ★★ ────────────────────────────────────────────────────────
 * Devuelve la suma de los n enteros y libera el arreglo, que ahora es de
 * esta función. (bad6) */
int sum_then_release(int *data, size_t n) {
    free(data);
    int sum = 0;
    for (size_t i = 0; i < n; i++) sum += data[i];
    return sum;
}

/* Libera las dos cadenas del par y deja los dos punteros en NULL. Ojo:
 * first y second pueden ser el mismo bloque. (bad7 y bad20) */
void pair_free(Pair *pair) {
    free(pair->first);
    free(pair->second);
    pair->first = NULL;
    pair->second = NULL;
}

/* ── Ejercicio 5 ★★ ────────────────────────────────────────────────────────
 * Devuelve una cadena NUEVA igual a `s` pero sin los espacios del principio.
 * Quien llama la libera con free. (bad9) */
char *trim_left_copy(const char *s) {
    size_t size = strlen(s) + 1;
    char *copy = malloc(size);
    if (copy == NULL) return NULL;
    memcpy(copy, s, size);
    while (*copy == ' ') copy++;
    return copy;
}

/* ── Ejercicio 6 ★★ ────────────────────────────────────────────────────────
 * Devuelve una cadena nueva "Hola, <name>". Quien llama la libera. (bad8) */
char *build_greeting(const char *name) {
    char *message = malloc(16);
    if (message == NULL) return NULL;
    message = malloc(strlen("Hola, ") + strlen(name) + 1);
    if (message == NULL) return NULL;
    sprintf(message, "Hola, %s", name);
    return message;
}

/* ── Ejercicio 7 ★★ ────────────────────────────────────────────────────────
 * Devuelve un contador nuevo que empieza en `start`. Quien llama lo usa
 * (*counter += 1) y lo libera con free. (bad10) */
int *make_counter(int start) {
    int counter = start;
    return &counter;
}

/* Cuántos elementos son mayores que cero. (bad11) */
int count_positives(const int a[], size_t n) {
    int count;
    for (size_t i = 0; i < n; i++)
        if (a[i] > 0) count++;
    return count;
}

/* ── Ejercicio 8 ★★★ ───────────────────────────────────────────────────────
 * Agrega `c` al final de la cadena dinámica *text, que tiene *length
 * caracteres (*text es NULL al principio, con *length == 0). Devuelve false
 * si no hay memoria: en ese caso *text y *length quedan como estaban y la
 * cadena sigue siendo válida. (bad13) */
bool push_char(char **text, size_t *length, char c) {
    *text = realloc(*text, *length + 2);
    if (*text == NULL) return false;
    (*text)[*length] = c;
    (*text)[*length + 1] = '\0';
    (*length)++;
    return true;
}

/* ── Ejercicio 9 ★★★ ───────────────────────────────────────────────────────
 * `buffer` tiene una cadena y lugar para `capacity` bytes. Si entra, agrega
 * `prefix` al principio y devuelve true: con "mundo" y "hola " queda
 * "hola mundo". Si no entra, no cambia nada y devuelve false. (bad14) */
bool insert_prefix(char *buffer, size_t capacity, const char *prefix) {
    size_t length = strlen(buffer), prefix_length = strlen(prefix);
    if (length + prefix_length + 1 > capacity) return false;
    memcpy(buffer + prefix_length, buffer, length + 1);
    memcpy(buffer, prefix, prefix_length);
    return true;
}

/* Escribe "<a> <b>" en `out`, que tiene lugar para `size` bytes. Si no
 * entra, escribe lo que entre (siempre terminado en '\0') y devuelve false.
 * (bad15) */
bool format_pair(char *out, size_t size, const char *a, const char *b) {
    sprintf(out, "%s %s", a, b);
    return true;
}

/* ── Ejercicio 10 ★★★ ──────────────────────────────────────────────────────
 * Una tabla de rows × cols enteros en cero, o NULL si no se puede reservar
 * (incluido el caso en que el tamaño no entra en un size_t). (bad4) */
int *alloc_table(size_t rows, size_t cols) {
    int *table = malloc(rows * cols * sizeof *table);
    if (table == NULL) return NULL;
    memset(table, 0, rows * cols * sizeof *table);
    return table;
}

/* Un buffer para un texto de `length` caracteres, con la cadena vacía
 * adentro. Si length es negativo o falla la reserva, NULL. (bad5 y bad12) */
char *alloc_text(int length) {
    char *text = malloc(length + 1);
    text[0] = '\0';
    return text;
}

/* ── Ejercicio 11 ★★★ ──────────────────────────────────────────────────────
 * La suma 0 + 1 + ... + n para n >= 0. Tiene que funcionar con n = 10
 * millones. (bad16) */
long long sum_to(long long n) {
    if (n == 0) return 0;
    return n + sum_to(n - 1);
}
