/* Solución de referencia del tema 06 · Memoria dinámica. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../exercises.h"

/* ── Ejercicio 1 ── */

/* `sizeof *array` toma el tamaño del tipo apuntado: si mañana el arreglo
 * pasa a ser de long, la línea del malloc sigue siendo correcta. */
int *create_array(int n, int value) {
    if (n <= 0) return NULL;
    int *array = malloc((size_t)n * sizeof *array);
    if (array == NULL) return NULL;
    for (int i = 0; i < n; i++) array[i] = value;
    return array;
}

int *even_numbers(int n) {
    int *array = create_array(n, 0);
    if (array == NULL) return NULL;
    for (int i = 0; i < n; i++) array[i] = 2 * i;
    return array;
}

/* ── Ejercicio 2 ── */

/* "sur" ocupa 4 bytes: 3 letras y el '\0'. */
char *my_strdup(const char *s) {
    if (s == NULL) return NULL;
    size_t size = strlen(s) + 1;
    char *copy = malloc(size);
    if (copy == NULL) return NULL;
    memcpy(copy, s, size);
    return copy;
}

/* ── Ejercicio 3 ── */

char *concat(const char *a, const char *b) {
    if (a == NULL) a = "";
    if (b == NULL) b = "";
    size_t length_a = strlen(a), length_b = strlen(b);
    char *result = malloc(length_a + length_b + 1);
    if (result == NULL) return NULL;
    memcpy(result, a, length_a);
    memcpy(result + length_a, b, length_b + 1); /* con el '\0' de b */
    return result;
}

/* ── Ejercicio 4 ── */

/* Con `a = realloc(a, ...)`, si realloc falla devuelve NULL y se pierde la
 * única referencia al bloque original, que sigue reservado: fuga de memoria
 * (y los datos quedan inaccesibles). Por eso se usa una variable aparte. */
int *grow_array(int *a, size_t old_n, size_t new_n, int fill) {
    if (new_n > SIZE_MAX / sizeof *a) return NULL;
    int *grown = realloc(a, new_n * sizeof *grown);
    if (grown == NULL) return NULL;
    for (size_t i = old_n; i < new_n; i++) grown[i] = fill;
    return grown;
}

/* ── Ejercicio 5 ── */

char *repeat(const char *s, int times) {
    if (times < 0) times = 0;
    size_t length = strlen(s);
    if (length != 0 && (size_t)times > (SIZE_MAX - 1) / length) return NULL;
    char *result = malloc(length * (size_t)times + 1);
    if (result == NULL) return NULL;
    for (int i = 0; i < times; i++) memcpy(result + i * length, s, length);
    result[length * (size_t)times] = '\0';
    return result;
}

char *join(const char *parts[], int n, const char *separator) {
    size_t separator_length = strlen(separator), total = 1;
    for (int i = 0; i < n; i++) total += strlen(parts[i]) + (i > 0 ? separator_length : 0);
    char *result = malloc(total);
    if (result == NULL) return NULL;
    size_t used = 0;
    for (int i = 0; i < n; i++) {
        if (i > 0) {
            memcpy(result + used, separator, separator_length);
            used += separator_length;
        }
        size_t length = strlen(parts[i]);
        memcpy(result + used, parts[i], length);
        used += length;
    }
    result[used] = '\0';
    return result;
}

/* ── Ejercicio 6 ── */

/* Primero las filas y después el arreglo de filas: si se liberara primero el
 * arreglo, matrix[i] leería memoria ya liberada. */
void free_matrix(int **matrix, int rows) {
    if (matrix == NULL) return;
    for (int i = 0; i < rows; i++) free(matrix[i]);
    free(matrix);
}

int **make_matrix(int rows, int cols) {
    if (rows <= 0 || cols <= 0) return NULL;
    int **matrix = malloc((size_t)rows * sizeof *matrix);
    if (matrix == NULL) return NULL;
    for (int i = 0; i < rows; i++) {
        matrix[i] = calloc((size_t)cols, sizeof *matrix[i]);
        if (matrix[i] == NULL) {
            free_matrix(matrix, i); /* sólo las i filas que se llegaron a reservar */
            return NULL;
        }
    }
    return matrix;
}

/* ── Ejercicio 7 ── */

void vec_init(IntVec *v) {
    v->data = NULL;
    v->len = 0;
    v->cap = 0;
}

/* Duplicar hace que n push cuesten O(n) en total (O(1) amortizado): cada
 * elemento se copia, en promedio, a lo sumo dos veces. Sumando 1, cada push
 * copiaría todo: O(n²). */
bool vec_push(IntVec *v, int x) {
    if (v->len == v->cap) {
        size_t new_cap = v->cap == 0 ? 4 : v->cap * 2;
        if (new_cap < v->cap || new_cap > SIZE_MAX / sizeof *v->data) return false;
        int *grown = realloc(v->data, new_cap * sizeof *grown);
        if (grown == NULL) return false; /* v no cambió */
        v->data = grown;
        v->cap = new_cap;
    }
    v->data[v->len++] = x;
    return true;
}

bool vec_pop(IntVec *v, int *out) {
    if (v->len == 0) return false;
    *out = v->data[--v->len];
    return true;
}

void vec_free(IntVec *v) {
    free(v->data);
    vec_init(v);
}

/* ── Ejercicio 8 ── */

void free_strings(char **parts, int count) {
    if (parts == NULL) return;
    for (int i = 0; i < count; i++) free(parts[i]);
    free(parts);
}

char **split(const char *s, char separator, int *count) {
    int pieces = 1;
    for (const char *c = s; *c != '\0'; c++)
        if (*c == separator) pieces++;

    char **parts = malloc((size_t)pieces * sizeof *parts);
    if (parts == NULL) return NULL;

    const char *start = s;
    for (int i = 0; i < pieces; i++) {
        size_t length = strcspn(start, (char[]){separator, '\0'});
        parts[i] = malloc(length + 1);
        if (parts[i] == NULL) {
            free_strings(parts, i);
            return NULL;
        }
        memcpy(parts[i], start, length);
        parts[i][length] = '\0';
        start += length + 1; /* saltea el separador */
    }
    *count = pieces;
    return parts;
}

/* ── Ejercicio 9 ── */

char *read_line(FILE *in) {
    size_t cap = 16, length = 0;
    char *buffer = malloc(cap);
    if (buffer == NULL) return NULL;
    int c;
    while ((c = fgetc(in)) != EOF && c != '\n') {
        if (length + 1 == cap) { /* siempre queda lugar para el '\0' */
            char *grown = realloc(buffer, cap * 2);
            if (grown == NULL) {
                free(buffer);
                return NULL;
            }
            buffer = grown;
            cap *= 2;
        }
        buffer[length++] = (char)c;
    }
    if (c == EOF && length == 0) {
        free(buffer);
        return NULL;
    }
    buffer[length] = '\0';
    return buffer;
}
