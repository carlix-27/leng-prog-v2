/* Solución de referencia del tema 08 · Errores de memoria (Guía 3).
 * Cada función explica el error de la versión original y cómo se arregla. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../exercises.h"

/* ── Ejercicio 1 ── */

/* DESBORDE DE BUFFER (stack-buffer-overflow). strcpy no sabe cuánto mide
 * dst: copia hasta el '\0' de src y escribe más allá del arreglo, pisando
 * otras variables o la dirección de retorno. Arreglo: copiar como máximo
 * size - 1 y terminar siempre. snprintf(dst, size, "%s", src) hace lo mismo. */
void copy_into(char *dst, size_t size, const char *src) {
    size_t i = 0;
    for (; i + 1 < size && src[i] != '\0'; i++) dst[i] = src[i];
    dst[i] = '\0';
}

/* ── Ejercicio 2 ── */

/* DESBORDE POR UNO (heap-buffer-overflow). strlen no cuenta el '\0', pero
 * strcpy lo copia: escribe un byte después del bloque. Arreglo: + 1. */
char *duplicate(const char *s) {
    char *copy = malloc(strlen(s) + 1);
    if (copy == NULL) return NULL;
    strcpy(copy, s);
    return copy;
}

/* DESBORDE POR UNO (heap-buffer-overflow). Con `i <= n` se escribe a[n], que
 * está fuera del bloque. Los índices válidos van de 0 a n - 1. */
int *filled(size_t n, int value) {
    int *a = malloc(n * sizeof *a);
    if (a == NULL) return NULL;
    for (size_t i = 0; i < n; i++) a[i] = value;
    return a;
}

/* ── Ejercicio 3 ── */

/* CADENA SIN TERMINAR. Sin el '\0', quien use out como cadena (printf,
 * strcmp, strlen) sigue leyendo más allá del arreglo hasta encontrar un 0
 * por casualidad: lectura fuera de límites. */
void make_initials(const char *first, const char *last, char out[3]) {
    out[0] = first[0];
    out[1] = last[0];
    out[2] = '\0';
}

/* ── Ejercicio 4 ── */

/* USO DESPUÉS DE LIBERAR (heap-use-after-free). Después de free(data) el
 * bloque ya no es nuestro: el heap puede habérselo dado a otro o haber
 * escrito sus datos de control ahí. Arreglo: usar primero, liberar al final. */
int sum_then_release(int *data, size_t n) {
    int sum = 0;
    for (size_t i = 0; i < n; i++) sum += data[i];
    free(data);
    return sum;
}

/* DOBLE LIBERACIÓN (double-free). Si first y second apuntan al mismo bloque,
 * se libera dos veces: el heap queda corrupto y suele terminar en abort.
 * Arreglo: liberar second sólo si es otro bloque. */
void pair_free(Pair *pair) {
    if (pair->second != pair->first) free(pair->second);
    free(pair->first);
    pair->first = NULL;
    pair->second = NULL;
}

/* ── Ejercicio 5 ── */

/* FREE INVÁLIDO (bad-free). Avanzar `copy` hace que la función devuelva un
 * puntero al medio del bloque, y free sólo acepta exactamente la dirección
 * que devolvió malloc. Además, se pierde la dirección del principio.
 * Arreglo: saltear los espacios en `s` y copiar desde ahí. */
char *trim_left_copy(const char *s) {
    while (*s == ' ') s++;
    size_t size = strlen(s) + 1;
    char *copy = malloc(size);
    if (copy == NULL) return NULL;
    memcpy(copy, s, size);
    return copy;
}

/* ── Ejercicio 6 ── */

/* FUGA DE MEMORIA. El segundo malloc pisa la única referencia al primer
 * bloque, que queda reservado y sin forma de liberarlo. Arreglo: un solo
 * malloc del tamaño justo (o free del primero antes de reasignar). */
char *build_greeting(const char *name) {
    char *message = malloc(strlen("Hola, ") + strlen(name) + 1);
    if (message == NULL) return NULL;
    sprintf(message, "Hola, %s", name);
    return message;
}

/* ── Ejercicio 7 ── */

/* PUNTERO COLGANTE (stack-use-after-return). `counter` vive en el stack de
 * make_counter y deja de existir al volver. GCC directamente devuelve NULL.
 * Arreglo: reservar el contador en el heap; quien llama lo libera. */
int *make_counter(int start) {
    int *counter = malloc(sizeof *counter);
    if (counter == NULL) return NULL;
    *counter = start;
    return counter;
}

/* VARIABLE SIN INICIALIZAR. Una local no empieza en 0: vale lo que haya
 * quedado en esa parte del stack. Las pruebas ensucian el stack antes de
 * llamar para que el error se note. */
int count_positives(const int a[], size_t n) {
    int count = 0;
    for (size_t i = 0; i < n; i++)
        if (a[i] > 0) count++;
    return count;
}

/* ── Ejercicio 8 ── */

/* REALLOC QUE PIERDE EL ORIGINAL. Si realloc falla devuelve NULL, pero el
 * bloque viejo sigue reservado. Con `*text = realloc(*text, ...)` se pisa la
 * única referencia: fuga, y quien llama pierde su cadena. Arreglo: guardar
 * el resultado en una variable aparte. */
bool push_char(char **text, size_t *length, char c) {
    char *grown = realloc(*text, *length + 2);
    if (grown == NULL) return false;
    grown[*length] = c;
    grown[*length + 1] = '\0';
    *text = grown;
    (*length)++;
    return true;
}

/* ── Ejercicio 9 ── */

/* MEMCPY CON SUPERPOSICIÓN (memcpy-param-overlap). Origen y destino se pisan,
 * y memcpy no garantiza nada en ese caso: puede copiar bytes que ya
 * sobrescribió. memmove sí contempla la superposición. */
bool insert_prefix(char *buffer, size_t capacity, const char *prefix) {
    size_t length = strlen(buffer), prefix_length = strlen(prefix);
    if (length + prefix_length + 1 > capacity) return false;
    memmove(buffer + prefix_length, buffer, length + 1);
    memcpy(buffer, prefix, prefix_length);
    return true;
}

/* DESBORDE CON SPRINTF. sprintf no conoce el tamaño de out. snprintf
 * escribe como máximo size bytes (con el '\0') y devuelve cuántos caracteres
 * HABRÍA escrito: si es >= size, el texto se cortó. */
bool format_pair(char *out, size_t size, const char *a, const char *b) {
    int needed = snprintf(out, size, "%s %s", a, b);
    return needed >= 0 && (size_t)needed < size;
}

/* ── Ejercicio 10 ── */

/* OVERFLOW EN EL TAMAÑO. rows * cols * sizeof(int) puede dar la vuelta y
 * reservar un bloque chico (hasta de 0 bytes): el memset y los usos
 * posteriores desbordan. calloc verifica la multiplicación y pone en cero;
 * para rows * cols hay que verificar a mano. */
int *alloc_table(size_t rows, size_t cols) {
    if (cols != 0 && rows > SIZE_MAX / cols) return NULL;
    return calloc(rows * cols, sizeof(int));
}

/* TAMAÑO NEGATIVO Y NULL SIN REVISAR. malloc recibe un size_t: -5 + 1 se
 * convierte en un número enorme, malloc falla y devuelve NULL, y la
 * escritura text[0] desreferencia NULL. Arreglo: validar y revisar. */
char *alloc_text(int length) {
    if (length < 0) return NULL;
    char *text = malloc((size_t)length + 1);
    if (text == NULL) return NULL;
    text[0] = '\0';
    return text;
}

/* ── Ejercicio 11 ── */

/* DESBORDE DEL STACK (stack-overflow). Cada llamada recursiva ocupa un marco
 * en el stack, que mide unos pocos MB: 10 millones de marcos no entran.
 * Arreglo: un ciclo (o la fórmula n(n+1)/2). */
long long sum_to(long long n) {
    long long sum = 0;
    for (long long i = 1; i <= n; i++) sum += i;
    return sum;
}
