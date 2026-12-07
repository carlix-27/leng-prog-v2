/* Tema 06 · Memoria dinámica. Las consignas están en exercises.c. */
#ifndef EXERCISES_H
#define EXERCISES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

/* Un arreglo que crece: `data` tiene lugar para `cap` enteros y los primeros
 * `len` están en uso. Vacío: {NULL, 0, 0}. */
typedef struct {
    int *data;
    size_t len;
    size_t cap;
} IntVec;

/* Ejercicio 1 */
int *create_array(int n, int value);
int *even_numbers(int n);

/* Ejercicio 2 */
char *my_strdup(const char *s);

/* Ejercicio 3 */
char *concat(const char *a, const char *b);

/* Ejercicio 4 */
int *grow_array(int *a, size_t old_n, size_t new_n, int fill);

/* Ejercicio 5 */
char *repeat(const char *s, int times);
char *join(const char *parts[], int n, const char *separator);

/* Ejercicio 6 */
int **make_matrix(int rows, int cols);
void free_matrix(int **matrix, int rows);

/* Ejercicio 7 */
void vec_init(IntVec *v);
bool vec_push(IntVec *v, int x);
bool vec_pop(IntVec *v, int *out);
void vec_free(IntVec *v);

/* Ejercicio 8 */
char **split(const char *s, char separator, int *count);
void free_strings(char **parts, int count);

/* Ejercicio 9 */
char *read_line(FILE *in);

#endif
