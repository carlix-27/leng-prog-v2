/* # 04 · Punteros
 *
 * & (la dirección de), * (lo que está en esa dirección), parámetros de
 * salida y punteros a punteros (clase C-01). En C todo se pasa por valor:
 * para que una función cambie una variable de quien llama, recibe su
 * dirección.
 *
 *     .\test.ps1 04-pointers
 *     .\test.ps1 04-pointers ej6
 */
#include <limits.h>
#include "exercises.h"
#include "todo.h"

/* ── Ejercicio 1 ★ ─────────────────────────────────────────────────────────
 * Intercambiá los valores apuntados: si x == 1 e y == 2, después de
 * swap(&x, &y) queda x == 2 e y == 1.
 * ¿Por qué `void swap(int a, int b)` no puede hacerlo? */
void swap(int *a, int *b) {
    TODO();
}

/* ── Ejercicio 2 ★ ─────────────────────────────────────────────────────────
 * Sumale `delta` al entero apuntado. */
void increment_by(int *x, int delta) {
    TODO();
}

/* Una función devuelve un solo valor. Para "devolver" dos, se escriben en
 * variables de quien llama: dejá el mínimo en *min y el máximo en *max.
 * n >= 1. */
void min_max(const int a[], int n, int *min, int *max) {
    TODO();
}

/* ── Ejercicio 3 ★★ ────────────────────────────────────────────────────────
 * División entera con parámetros de salida opcionales.
 * - Si b == 0, devolvé false sin escribir nada.
 * - Si no, escribí a / b en *quotient y a % b en *remainder y devolvé true.
 * - Cualquiera de los dos punteros puede ser NULL: quien llama no quiere ese
 *   resultado. En ese caso no lo escribas. */
bool divide(int a, int b, int *quotient, int *remainder) {
    TODO();
}

/* ── Ejercicio 4 ★★ ────────────────────────────────────────────────────────
 * Ordená los tres valores de menor a mayor: después de sort3(&x, &y, &z),
 * x <= y <= z. Usá swap: ¿qué le pasás, a, *a o &a? */
void sort3(int *a, int *b, int *c) {
    TODO();
}

/* ── Ejercicio 5 ★★ ────────────────────────────────────────────────────────
 * Devolvé un puntero al primer elemento igual a `target`, o NULL si no hay.
 * Con ese puntero, quien llama puede modificar el elemento: *p = 0. */
int *find_first(int a[], int n, int target) {
    TODO();
}

/* Un puntero al mayor elemento (el primero, si se repite), o NULL si n == 0.
 * ¿Hasta cuándo es válido el puntero que devolvés? */
int *max_element(int a[], int n) {
    TODO();
}

/* ── Ejercicio 6 ★★ ────────────────────────────────────────────────────────
 * Punteros a punteros. Intercambiá A DÓNDE apuntan *a y *b, sin tocar los
 * valores apuntados. Si p apunta a x y q apunta a y, después de
 * swap_pointers(&p, &q), p apunta a y, q apunta a x, y x e y no cambian. */
void swap_pointers(int **a, int **b) {
    TODO();
}

/* Hacé que *out apunte al mayor de *a y *b (a `a` si son iguales). */
void point_to_larger(int **out, int *a, int *b) {
    TODO();
}

/* ── Ejercicio 7 ★★ ────────────────────────────────────────────────────────
 * Sumale `delta` minutos (puede ser negativo) a la hora *hours:*minutes de
 * un reloj de 24 horas. 23:50 + 20 da 00:10; 00:10 - 20 da 23:50.
 * Ojo: en C, -20 % 1440 es -20. */
void add_minutes(int *hours, int *minutes, int delta) {
    TODO();
}

/* ── Ejercicio 8 ★★★ ───────────────────────────────────────────────────────
 * Convertí un texto a int, como atoi pero con validación. El texto es un
 * signo opcional ('+' o '-') seguido de uno o más dígitos, y nada más.
 * "123", "-45" y "+7" son válidos; "", "-", "12a", " 3" y "2147483648" (no
 * entra en un int) no lo son.
 * Si es válido, escribí el valor en *out y devolvé true. Si no, devolvé
 * false SIN modificar *out. Ojo con INT_MIN: "-2147483648" es válido.
 * Usá índices (s[i]); la aritmética de punteros llega en el tema 09. */
bool str_to_int(const char *s, int *out) {
    TODO();
}

/* ── Ejercicio 9 ★★★ ───────────────────────────────────────────────────────
 * Leé una hora con el formato exacto "HH:MM" (cinco caracteres): horas de
 * 00 a 23 y minutos de 00 a 59. "09:05" da 9 y 5.
 * Si es válida, escribí *hours y *minutes y devolvé true. Si no ("24:00",
 * "9:05", "12:60", "12:345"), devolvé false sin modificar nada. */
bool parse_time(const char *s, int *hours, int *minutes) {
    TODO();
}
