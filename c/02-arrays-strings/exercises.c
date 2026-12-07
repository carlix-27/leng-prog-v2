/* # 02 · Arreglos y cadenas
 *
 * Arreglos de tamaño fijo, cadenas terminadas en '\0' y recorridos con
 * índices (clase C-01 y Guía 1). Todavía sin aritmética de punteros: eso
 * llega en el tema 09.
 *
 * Una función no sabe cuánto mide un arreglo que recibe: por eso cada
 * función recibe `n`. Las cadenas no necesitan `n` porque terminan en '\0'.
 *
 *     .\test.ps1 02-arrays-strings
 *     .\test.ps1 02-arrays-strings ej5
 */
#include <ctype.h>
#include "exercises.h"
#include "todo.h"

/* ── Ejercicio 1 ★ ─────────────────────────────────────────────────────────
 * Estadísticas de un arreglo (Guía 1). En los tres casos n >= 1.
 * array_average({1, 2}, 2) == 1.5: ojo con la división entera. */
int array_max(const int a[], int n) {
    TODO();
}

int array_min(const int a[], int n) {
    TODO();
}

double array_average(const int a[], int n) {
    TODO();
}

/* ── Ejercicio 2 ★ ─────────────────────────────────────────────────────────
 * Rotá el arreglo una posición a la derecha, en el mismo arreglo (Guía 1):
 * {1, 2, 3, 4, 5} queda {5, 1, 2, 3, 4}. Con n <= 1 no cambia nada.
 * ¿En qué orden tenés que recorrer para no pisar valores? */
void rotate_right(int a[], int n) {
    TODO();
}

/* ── Ejercicio 3 ★ ─────────────────────────────────────────────────────────
 * Tu propia versión de strlen: cuántos caracteres hay antes del '\0'. */
int my_strlen(const char s[]) {
    TODO();
}

/* Tu propia versión de strcmp (Guía 1). Devolvé un número negativo si `a` va
 * antes que `b` en orden alfabético (por código ASCII), 0 si son iguales y
 * un número positivo si va después. "abc" < "abd" y "ab" < "abc".
 * Compará los caracteres como unsigned char. */
int my_strcmp(const char a[], const char b[]) {
    TODO();
}

/* ── Ejercicio 4 ★★ ────────────────────────────────────────────────────────
 * Invertí la cadena en el lugar: "hola" queda "aloh". */
void reverse_string(char s[]) {
    TODO();
}

/* Pasá las letras a mayúscula en el lugar: "Hola, mundo 1" queda
 * "HOLA, MUNDO 1". Podés usar toupper de <ctype.h>, pero pasale
 * (unsigned char)s[i]: ¿por qué? */
void to_upper(char s[]) {
    TODO();
}

/* ── Ejercicio 5 ★★ ────────────────────────────────────────────────────────
 * ¿Es palíndromo, ignorando espacios y mayúsculas? (Guía 1)
 * "Anita lava la tina" sí, "Neuquen" sí, "hola" no. La cadena vacía sí.
 * Hacelo sin copiar la cadena: dos índices que se acercan. */
bool is_palindrome(const char s[]) {
    TODO();
}

/* ── Ejercicio 6 ★★ ────────────────────────────────────────────────────────
 * Cuántas veces aparece cada letra (Guía 1, "Frecuencia de letras"), sin
 * distinguir mayúsculas: counts[0] para la 'a', counts[25] para la 'z'. Lo que
 * no es letra se ignora. Poné el arreglo en cero antes de contar: quien llama
 * puede pasarlo con basura. */
void letter_frequency(const char s[], int counts[26]) {
    TODO();
}

/* Dos textos son anagramas si tienen las mismas letras la misma cantidad de
 * veces, sin contar mayúsculas ni lo que no es letra: "Roma" y "amor".
 * Reusá letter_frequency. */
bool is_anagram(const char a[], const char b[]) {
    TODO();
}

/* ── Ejercicio 7 ★★ ────────────────────────────────────────────────────────
 * Cuántas palabras hay. Una palabra es una secuencia de caracteres separada
 * por espacios, tabs o saltos de línea: "  Hola   mundo\n" tiene 2.
 * Pista: contá los comienzos de palabra. */
int count_words(const char s[]) {
    TODO();
}

/* ── Ejercicio 8 ★★ ────────────────────────────────────────────────────────
 * Búsqueda binaria en un arreglo ordenado de menor a mayor (Guía 1).
 * Devolvé el índice de `target`, o -1 si no está. */
int binary_search(const int a[], int n, int target) {
    TODO();
}

/* La misma búsqueda sin `for`, `while` ni `do`: sólo `if` y `goto`
 * (Guía 1). Después compará las dos versiones: ¿cuál se entiende mejor? */
int binary_search_goto(const int a[], int n, int target) {
    TODO();
}

/* ── Ejercicio 9 ★★★ ───────────────────────────────────────────────────────
 * Compactá los espacios en el lugar (Guía 1): cada secuencia de espacios
 * ' ' queda como un solo espacio, también en los extremos.
 * "  sol   y mar " queda " sol y mar ". Devolvé la nueva longitud.
 * Usá dos índices: uno para leer y otro para escribir. No uses otro arreglo.
 * ¿Por qué no se puede probar con compact_spaces("  sol")? */
int compact_spaces(char s[]) {
    TODO();
}

/* ── Ejercicio 10 ★★★ ──────────────────────────────────────────────────────
 * Mezclá dos arreglos ordenados en `out`, que tiene lugar para na + nb
 * elementos. Con valores iguales, primero el de `a`.
 * {1, 4, 9} y {2, 4, 10, 12} dan {1, 2, 4, 4, 9, 10, 12}. */
void merge_sorted(const int a[], int na, const int b[], int nb, int out[]) {
    TODO();
}

/* Sacá los repetidos en el lugar, conservando la primera aparición de cada
 * valor y el orden: {3, 1, 3, 2, 1} queda {3, 1, 2}. Devolvé cuántos quedan.
 * Lo que haya después de esa cantidad no importa. */
int remove_duplicates(int a[], int n) {
    TODO();
}
