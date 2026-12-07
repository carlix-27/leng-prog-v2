/* Tema 04 · Punteros. Las consignas están en exercises.c. */
#ifndef EXERCISES_H
#define EXERCISES_H

#include <stdbool.h>

/* Ejercicio 1 */
void swap(int *a, int *b);

/* Ejercicio 2 */
void increment_by(int *x, int delta);
void min_max(const int a[], int n, int *min, int *max);

/* Ejercicio 3 */
bool divide(int a, int b, int *quotient, int *remainder);

/* Ejercicio 4 */
void sort3(int *a, int *b, int *c);

/* Ejercicio 5 */
int *find_first(int a[], int n, int target);
int *max_element(int a[], int n);

/* Ejercicio 6 */
void swap_pointers(int **a, int **b);
void point_to_larger(int **out, int *a, int *b);

/* Ejercicio 7 */
void add_minutes(int *hours, int *minutes, int delta);

/* Ejercicio 8 */
bool str_to_int(const char *s, int *out);

/* Ejercicio 9 */
bool parse_time(const char *s, int *hours, int *minutes);

#endif
