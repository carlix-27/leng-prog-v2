/* Tema 08 · Errores de memoria (Guía 3). Las consignas están en exercises.c. */
#ifndef EXERCISES_H
#define EXERCISES_H

#include <stdbool.h>
#include <stddef.h>

/* Dos cadenas reservadas con malloc. Pueden ser el MISMO bloque. */
typedef struct {
    char *first;
    char *second;
} Pair;

/* Ejercicio 1 */
void copy_into(char *dst, size_t size, const char *src);

/* Ejercicio 2 */
char *duplicate(const char *s);
int *filled(size_t n, int value);

/* Ejercicio 3 */
void make_initials(const char *first, const char *last, char out[3]);

/* Ejercicio 4 */
int sum_then_release(int *data, size_t n);
void pair_free(Pair *pair);

/* Ejercicio 5 */
char *trim_left_copy(const char *s);

/* Ejercicio 6 */
char *build_greeting(const char *name);

/* Ejercicio 7 */
int *make_counter(int start);
int count_positives(const int a[], size_t n);

/* Ejercicio 8 */
bool push_char(char **text, size_t *length, char c);

/* Ejercicio 9 */
bool insert_prefix(char *buffer, size_t capacity, const char *prefix);
bool format_pair(char *out, size_t size, const char *a, const char *b);

/* Ejercicio 10 */
int *alloc_table(size_t rows, size_t cols);
char *alloc_text(int length);

/* Ejercicio 11 */
long long sum_to(long long n);

#endif
