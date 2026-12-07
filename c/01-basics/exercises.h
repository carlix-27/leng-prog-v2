/* Tema 01 · Fundamentos. Las consignas están en exercises.c. */
#ifndef EXERCISES_H
#define EXERCISES_H

#include <stdbool.h>
#include <stdio.h>

/* Ejercicio 1 */
double celsius_to_fahrenheit(double celsius);
double fahrenheit_to_celsius(double fahrenheit);

/* Ejercicio 2 */
bool is_even(int n);
bool is_odd(int n);
long long sum_to_for(int n);
long long sum_to_while(int n);

/* Ejercicio 3 */
long long factorial(int n);

/* Ejercicio 4 */
long long fibonacci(int n);

/* Ejercicio 5 */
void celsius_table(FILE *out, int steps);

/* Ejercicio 6 */
int parity_report(FILE *in, FILE *out);

/* Ejercicio 7 */
bool is_leap_year(int year);
int days_in_month(int month, int year);

/* Ejercicio 8 */
int gcd(int a, int b);
bool is_prime(int n);

/* Ejercicio 9 */
long long binomial(int n, int k);

/* Ejercicio 10 */
int collatz_steps(long long n);
long long longest_collatz(long long limit);

#endif
