/* Solución de referencia del tema 01 · Fundamentos. */
#include "../exercises.h"

/* Los extremos de la tabla del ejercicio 5. */
#define TABLE_MIN 0
#define TABLE_MAX 300

/* ── Ejercicio 1 ── */

/* `celsius * 9 / 5` empieza por un double, así que toda la cuenta se hace en
 * double. `9 / 5 * celsius` empieza por 9 / 5, una división entera que vale 1. */
double celsius_to_fahrenheit(double celsius) {
    return celsius * 9 / 5 + 32;
}

double fahrenheit_to_celsius(double fahrenheit) {
    return (fahrenheit - 32) * 5 / 9;
}

/* ── Ejercicio 2 ── */

bool is_even(int n) {
    return n % 2 == 0;
}

/* `n % 2 == 1` falla con los negativos impares, porque -3 % 2 == -1. */
bool is_odd(int n) {
    return n % 2 != 0;
}

long long sum_to_for(int n) {
    long long sum = 0;
    for (int i = 1; i <= n; i++) sum += i;
    return sum;
}

long long sum_to_while(int n) {
    long long sum = 0;
    int i = 1;
    while (i <= n) {
        sum += i;
        i++;
    }
    return sum;
}

/* ── Ejercicio 3 ── */

/* 21! = 51090942171709440000 no entra en un long long (máximo ≈ 9.2 · 10^18).
 * El overflow de enteros con signo es comportamiento indefinido. */
long long factorial(int n) {
    if (n < 0) return -1;
    long long result = 1;
    while (n > 1) {
        result *= n;
        n--;
    }
    return result;
}

/* ── Ejercicio 4 ── */

/* La versión "obvia" que lleva el término actual y el siguiente calcula
 * fibonacci(n + 1) en la última vuelta: con n = 92 eso ya no entra en un
 * long long. Esta versión se detiene justo en fibonacci(n). */
long long fibonacci(int n) {
    if (n < 0) return -1;
    if (n == 0) return 0;
    long long previous = 0, current = 1;
    for (int i = 2; i <= n; i++) {
        long long next = previous + current;
        previous = current;
        current = next;
    }
    return current;
}

/* ── Ejercicio 5 ── */

void celsius_table(FILE *out, int steps) {
    if (steps < 1) return;
    fprintf(out, "C\tF\n");
    for (int i = 0; i <= steps; i++) {
        double celsius = TABLE_MIN + (double)(TABLE_MAX - TABLE_MIN) * i / steps;
        fprintf(out, "%.1f\t%.1f\n", celsius, celsius_to_fahrenheit(celsius));
    }
}

/* ── Ejercicio 6 ── */

/* fscanf devuelve 1 si leyó el entero, 0 si encontró otra cosa y EOF si se
 * terminó el archivo. Por eso se compara con 1. */
int parity_report(FILE *in, FILE *out) {
    int value, count = 0;
    while (fscanf(in, "%d", &value) == 1) {
        fprintf(out, "%d es %s\n", value, is_even(value) ? "par" : "impar");
        count++;
    }
    return count;
}

/* ── Ejercicio 7 ── */

bool is_leap_year(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

/* Los `case` sin `break` caen en el siguiente: así se agrupan los meses. */
int days_in_month(int month, int year) {
    switch (month) {
    case 1: case 3: case 5: case 7: case 8: case 10: case 12:
        return 31;
    case 4: case 6: case 9: case 11:
        return 30;
    case 2:
        return is_leap_year(year) ? 29 : 28;
    default:
        return 0;
    }
}

/* ── Ejercicio 8 ── */

int gcd(int a, int b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) {
        int rest = a % b;
        a = b;
        b = rest;
    }
    return a;
}

/* Con n = INT_MAX, `i * i` llega a 46341² > INT_MAX: overflow con signo, que
 * es comportamiento indefinido. `i <= n / i` hace la misma comparación sin
 * pasarse. */
bool is_prime(int n) {
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;
    for (int i = 3; i <= n / i; i += 2)
        if (n % i == 0) return false;
    return true;
}

/* ── Ejercicio 9 ── */

/* Después de multiplicar, result vale C(n, i - 1) · (n - i + 1), que es
 * i · C(n, i): por eso dividir por i es exacto. Dividir primero perdería los
 * decimales. */
long long binomial(int n, int k) {
    if (k < 0 || k > n) return 0;
    if (k > n - k) k = n - k; /* C(n, k) == C(n, n - k): menos pasos. */
    long long result = 1;
    for (int i = 1; i <= k; i++) result = result * (n - i + 1) / i;
    return result;
}

/* ── Ejercicio 10 ── */

int collatz_steps(long long n) {
    if (n < 1) return -1;
    int steps = 0;
    while (n != 1) {
        n = n % 2 == 0 ? n / 2 : 3 * n + 1;
        steps++;
    }
    return steps;
}

long long longest_collatz(long long limit) {
    if (limit < 1) return 0;
    long long best = 1;
    int best_steps = 0;
    for (long long n = 2; n <= limit; n++) {
        int steps = collatz_steps(n);
        if (steps > best_steps) {
            best = n;
            best_steps = steps;
        }
    }
    return best;
}
