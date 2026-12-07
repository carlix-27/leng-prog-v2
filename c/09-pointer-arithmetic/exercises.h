/* Tema 09 · Aritmética de punteros. Las consignas están en exercises.c. */
#ifndef EXERCISES_H
#define EXERCISES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

/* Ejercicio 1 */
void print_array(FILE *out, const int *a, size_t n);
size_t str_length(const char *s);

/* Ejercicio 2 */
void reverse_in_place(int *a, size_t n);

/* Ejercicio 3 */
long long sum_range(const int *begin, const int *end);
int *find_value(int *begin, int *end, int value);

/* Ejercicio 4 */
char *str_copy(char *dst, const char *src);
const char *str_find_char(const char *s, char c);

/* Ejercicio 5 */
const char *str_find(const char *haystack, const char *needle);

/* Ejercicio 6 */
size_t remove_value(int *a, size_t n, int value);
char *trim(char *s);

/* Ejercicio 7 */
long long matrix_trace(const int *m, size_t n);
void transpose(const int *src, int *dst, size_t rows, size_t cols);

/* Ejercicio 8 */
void *my_memcpy(void *dst, const void *src, size_t n);
void *my_memmove(void *dst, const void *src, size_t n);

/* Ejercicio 9 */
void generic_swap(void *a, void *b, size_t size);
void generic_reverse(void *base, size_t n, size_t size);

/* Ejercicio 10 */
void generic_insertion_sort(void *base, size_t n, size_t size,
                            int (*compare)(const void *, const void *));

/* Ejercicio 11 */
size_t split_fields(char *line, char separator, char **fields, size_t max);

/* Ejercicio 12 */
bool next_int(const char **cursor, int *out);
long long sum_ints(const char *text);

#endif
