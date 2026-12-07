/* Solución de referencia del tema 04 · Punteros. */
#include <limits.h>
#include "../exercises.h"

/* ── Ejercicio 1 ── */

/* Con `void swap(int a, int b)` la función recibe copias: intercambiaría sus
 * copias y las variables de quien llama no cambiarían. */
void swap(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

/* ── Ejercicio 2 ── */

void increment_by(int *x, int delta) {
    *x += delta;
}

void min_max(const int a[], int n, int *min, int *max) {
    *min = *max = a[0];
    for (int i = 1; i < n; i++) {
        if (a[i] < *min) *min = a[i];
        if (a[i] > *max) *max = a[i];
    }
}

/* ── Ejercicio 3 ── */

bool divide(int a, int b, int *quotient, int *remainder) {
    if (b == 0) return false;
    if (quotient != NULL) *quotient = a / b;
    if (remainder != NULL) *remainder = a % b;
    return true;
}

/* ── Ejercicio 4 ── */

/* `a` ya es un puntero: se le pasa a swap tal cual. `&a` sería la dirección
 * de la variable local `a` (un int **) y `*a` sería el valor (un int). */
void sort3(int *a, int *b, int *c) {
    if (*a > *b) swap(a, b);
    if (*b > *c) swap(b, c);
    if (*a > *b) swap(a, b);
}

/* ── Ejercicio 5 ── */

int *find_first(int a[], int n, int target) {
    for (int i = 0; i < n; i++)
        if (a[i] == target) return &a[i];
    return NULL;
}

/* El puntero apunta dentro del arreglo de quien llama: vale mientras ese
 * arreglo exista. Si el arreglo es local de una función que ya terminó, el
 * puntero queda colgando. */
int *max_element(int a[], int n) {
    if (n == 0) return NULL;
    int *best = &a[0];
    for (int i = 1; i < n; i++)
        if (a[i] > *best) best = &a[i];
    return best;
}

/* ── Ejercicio 6 ── */

/* Es el mismo swap del ejercicio 1, con int * en lugar de int. */
void swap_pointers(int **a, int **b) {
    int *tmp = *a;
    *a = *b;
    *b = tmp;
}

void point_to_larger(int **out, int *a, int *b) {
    *out = *a >= *b ? a : b;
}

/* ── Ejercicio 7 ── */

#define MINUTES_PER_DAY (24 * 60)

void add_minutes(int *hours, int *minutes, int delta) {
    int total = (*hours * 60 + *minutes + delta) % MINUTES_PER_DAY;
    if (total < 0) total += MINUTES_PER_DAY;
    *hours = total / 60;
    *minutes = total % 60;
}

/* ── Ejercicio 8 ── */

/* Se acumula en long long y se corta apenas se pasa de 2147483648 (el valor
 * absoluto de INT_MIN), así ni siquiera el long long desborda con textos
 * muy largos. */
bool str_to_int(const char *s, int *out) {
    int i = 0;
    bool negative = false;
    if (s[i] == '+' || s[i] == '-') {
        negative = s[i] == '-';
        i++;
    }
    if (s[i] == '\0') return false; /* vacío o sólo el signo */

    long long value = 0;
    for (; s[i] != '\0'; i++) {
        if (s[i] < '0' || s[i] > '9') return false;
        value = value * 10 + (s[i] - '0');
        if (value > -(long long)INT_MIN) return false;
    }
    if (negative) value = -value;
    if (value > INT_MAX) return false;
    *out = (int)value;
    return true;
}

/* ── Ejercicio 9 ── */

static bool is_digit(char c) {
    return c >= '0' && c <= '9';
}

/* Los resultados se calculan en variables locales y recién se escriben al
 * final, cuando se sabe que todo es válido. */
bool parse_time(const char *s, int *hours, int *minutes) {
    for (int i = 0; i < 5; i++) {
        bool ok = i == 2 ? s[i] == ':' : is_digit(s[i]);
        if (!ok) return false; /* también corta en el '\0' de un texto corto */
    }
    if (s[5] != '\0') return false;
    int h = (s[0] - '0') * 10 + (s[1] - '0');
    int m = (s[3] - '0') * 10 + (s[4] - '0');
    if (h > 23 || m > 59) return false;
    *hours = h;
    *minutes = m;
    return true;
}
