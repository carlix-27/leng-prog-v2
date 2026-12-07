/* Tema 02 · Arreglos y cadenas. Las consignas están en exercises.c. */
#ifndef EXERCISES_H
#define EXERCISES_H

#include <stdbool.h>

/* Ejercicio 1 */
int array_max(const int a[], int n);
int array_min(const int a[], int n);
double array_average(const int a[], int n);

/* Ejercicio 2 */
void rotate_right(int a[], int n);

/* Ejercicio 3 */
int my_strlen(const char s[]);
int my_strcmp(const char a[], const char b[]);

/* Ejercicio 4 */
void reverse_string(char s[]);
void to_upper(char s[]);

/* Ejercicio 5 */
bool is_palindrome(const char s[]);

/* Ejercicio 6 */
void letter_frequency(const char s[], int counts[26]);
bool is_anagram(const char a[], const char b[]);

/* Ejercicio 7 */
int count_words(const char s[]);

/* Ejercicio 8 */
int binary_search(const int a[], int n, int target);
int binary_search_goto(const int a[], int n, int target);

/* Ejercicio 9 */
int compact_spaces(char s[]);

/* Ejercicio 10 */
void merge_sorted(const int a[], int na, const int b[], int nb, int out[]);
int remove_duplicates(int a[], int n);

#endif
