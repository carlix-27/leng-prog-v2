/* # 01 · Fundamentos
 *
 * Tipos, operadores, control de flujo, funciones y #define (clase C-01 y
 * Guía 1). Cada función tiene la consigna arriba: borrá el TODO() y escribí
 * el cuerpo.
 *
 *     .\test.ps1 01-basics          todas las pruebas
 *     .\test.ps1 01-basics ej3      sólo el ejercicio 3
 */
#include "exercises.h"
#include "todo.h"

/* ── Ejercicio 1 ★ ─────────────────────────────────────────────────────────
 * Convertí temperaturas: F = C · 9/5 + 32, y al revés.
 * celsius_to_fahrenheit(100) == 212, fahrenheit_to_celsius(212) == 100.
 * ¿Por qué `9 / 5 * celsius` da mal y `celsius * 9 / 5` da bien? */
double celsius_to_fahrenheit(double celsius) {
    TODO();
}

double fahrenheit_to_celsius(double fahrenheit) {
    TODO();
}

/* ── Ejercicio 2 ★ ─────────────────────────────────────────────────────────
 * Par o impar (Guía 1). Tienen que funcionar también con negativos.
 * Ojo: en C, -3 % 2 vale -1, no 1. */
bool is_even(int n) {
    TODO();
}

bool is_odd(int n) {
    TODO();
}

/* Suma de 1 a n (Guía 1): una versión con `for` y otra con `while`.
 * Si n <= 0, la suma es 0. sum_to_for(10) == 55.
 * ¿Por qué el resultado es long long y no int? Probá con n = 100000. */
long long sum_to_for(int n) {
    TODO();
}

long long sum_to_while(int n) {
    TODO();
}

/* ── Ejercicio 3 ★ ─────────────────────────────────────────────────────────
 * Factorial con `while` (Guía 1). factorial(0) == 1, factorial(5) == 120.
 * Si n es negativo, devolvé -1. Alcanza hasta n = 20: ¿qué pasa con 21? */
long long factorial(int n) {
    TODO();
}

/* ── Ejercicio 4 ★★ ────────────────────────────────────────────────────────
 * El n-ésimo número de Fibonacci (Guía 1), sin recursión:
 * fibonacci(0) == 0, fibonacci(1) == 1, fibonacci(10) == 55.
 * Vale para 0 <= n <= 92. Si n es negativo, devolvé -1.
 * Pista: dos variables que avanzan juntas. Ojo con calcular un término de
 * más: fibonacci(93) ya no entra en un long long. */
long long fibonacci(int n) {
    TODO();
}

/* ── Ejercicio 5 ★★ ────────────────────────────────────────────────────────
 * Tabla Celsius → Fahrenheit de 0 a 300 grados en `steps` pasos iguales
 * (Guía 1). Sin números mágicos: definí los extremos con #define.
 *
 * Escribí en `out` con fprintf (es como printf, pero a un archivo).
 * Primero el encabezado "C\tF\n" y después una fila por temperatura, con el
 * formato "%.1f\t%.1f\n". Con steps == 3:
 *
 *     C       F
 *     0.0     32.0
 *     100.0   212.0
 *     200.0   392.0
 *     300.0   572.0
 *
 * Si steps < 1, no escribas nada. */
void celsius_table(FILE *out, int steps) {
    TODO();
}

/* ── Ejercicio 6 ★★ ────────────────────────────────────────────────────────
 * Leé enteros de `in` con fscanf hasta que se termine el archivo o aparezca
 * algo que no sea un número. Por cada uno escribí en `out` "4 es par\n" o
 * "-3 es impar\n". Devolvé cuántos números leíste.
 *
 * Con in = stdin y out = stdout es el programa de la Guía 1 que lee del
 * teclado. Pista: fscanf devuelve cuántos valores pudo leer. */
int parity_report(FILE *in, FILE *out) {
    TODO();
}

/* ── Ejercicio 7 ★★ ────────────────────────────────────────────────────────
 * Un año es bisiesto si es divisible por 4, salvo los divisibles por 100 que
 * no son divisibles por 400. 2024 y 2000 sí; 1900 y 2023 no. */
bool is_leap_year(int year) {
    TODO();
}

/* Días del mes (1 = enero ... 12 = diciembre). Usá `switch`.
 * Si el mes no existe, devolvé 0. ¿Qué pasa si te olvidás un `break`? */
int days_in_month(int month, int year) {
    TODO();
}

/* ── Ejercicio 8 ★★ ────────────────────────────────────────────────────────
 * Máximo común divisor con el algoritmo de Euclides. El resultado es
 * siempre >= 0: gcd(-48, 18) == 6, gcd(7, 0) == 7, gcd(0, 0) == 0. */
int gcd(int a, int b) {
    TODO();
}

/* ¿Es primo? Los números menores que 2 no lo son. Probá divisores hasta la
 * raíz de n. Tiene que funcionar con n = 2147483647 (INT_MAX, que es primo):
 * ¿por qué `i * i <= n` es un problema ahí y `i <= n / i` no? */
bool is_prime(int n) {
    TODO();
}

/* ── Ejercicio 9 ★★★ ───────────────────────────────────────────────────────
 * Combinatorio C(n, k) para 0 <= n <= 60. Si k < 0 o k > n, vale 0.
 * binomial(52, 5) == 2598960, binomial(60, 30) == 118264581564861424.
 *
 * factorial(n) / (factorial(k) * factorial(n - k)) no sirve: 21! ya no entra
 * en un long long. Calculalo multiplicando y dividiendo de a un paso:
 * C(n, k) = C(n, k - 1) · (n - k + 1) / k. ¿Por qué la división siempre es
 * exacta si multiplicás antes de dividir? */
long long binomial(int n, int k) {
    TODO();
}

/* ── Ejercicio 10 ★★★ ──────────────────────────────────────────────────────
 * Collatz: si n es par, pasa a n / 2; si es impar, a 3n + 1. Contá cuántos
 * pasos hacen falta para llegar a 1: collatz_steps(1) == 0,
 * collatz_steps(6) == 8, collatz_steps(27) == 111. Si n < 1, devolvé -1. */
int collatz_steps(long long n) {
    TODO();
}

/* Entre 1 y limit (inclusive), el número que más pasos necesita. Si hay
 * empate, el menor. longest_collatz(10) == 9. Si limit < 1, devolvé 0.
 * Reusá collatz_steps. */
long long longest_collatz(long long limit) {
    TODO();
}
