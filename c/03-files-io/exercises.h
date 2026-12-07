/* Tema 03 · Archivos y entrada/salida. Las consignas están en exercises.c. */
#ifndef EXERCISES_H
#define EXERCISES_H

#include <stdbool.h>
#include <stdio.h>

/* Ejercicio 1 */
long count_chars(FILE *in);

/* Ejercicio 2 */
void copy_file(FILE *in, FILE *out);
long count_lines(FILE *in);

/* Ejercicio 3 */
void count_whitespace(FILE *in, long counts[3]);

/* Ejercicio 4 */
void compact_spaces_file(FILE *in, FILE *out);

/* Ejercicio 5 */
void words_per_line(FILE *in, FILE *out);

/* Ejercicio 6 */
bool write_numbers(const char *path, const int values[], int n);
int read_numbers(const char *path, int out[], int max);

/* Ejercicio 7 */
int stats_report(FILE *in, FILE *out);

/* Ejercicio 8 */
void word_length_histogram(FILE *in, FILE *out);

/* Ejercicio 9 */
long longest_line(FILE *in, char out[], int size);

#endif
