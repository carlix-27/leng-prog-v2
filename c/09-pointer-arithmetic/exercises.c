/* # 09 · Aritmética de punteros
 *
 * p + i, *p++, la resta de punteros, recorridos con [begin, end), void * y
 * punteros a funciones (clases C-01 y C-02, Guía 2).
 *
 * REGLA DEL TEMA: no uses corchetes para acceder (nada de a[i]). Todo se
 * hace moviendo punteros y con *. Recordá que a[i] es exactamente *(a + i):
 * el ejercicio es pensar en direcciones, no en índices.
 *
 *     .\test.ps1 09-pointer-arithmetic
 *     .\test.ps1 09-pointer-arithmetic ej8
 */
#include "exercises.h"
#include "todo.h"

/* ── Ejercicio 1 ★ ─────────────────────────────────────────────────────────
 * Imprimí el arreglo como "[1, 2, 3]\n" ("[]\n" si n == 0) recorriéndolo con
 * un puntero (Guía 2). Pista: for (const int *p = a; p < a + n; p++). */
void print_array(FILE *out, const int *a, size_t n) {
    TODO();
}

/* La longitud de una cadena (Guía 2): avanzá un puntero hasta el '\0' y
 * devolvé la RESTA entre el final y el principio. */
size_t str_length(const char *s) {
    TODO();
}

/* ── Ejercicio 2 ★ ─────────────────────────────────────────────────────────
 * Invertí el arreglo en el lugar con dos punteros, uno al primero y otro al
 * último, que se acercan (Guía 2). Ojo con n == 0: ¿a qué apunta a + n - 1? */
void reverse_in_place(int *a, size_t n) {
    TODO();
}

/* ── Ejercicio 3 ★ ─────────────────────────────────────────────────────────
 * Rangos [begin, end): begin apunta al primero y end apunta UNA POSICIÓN
 * DESPUÉS del último (es válido calcularlo y compararlo, pero no leerlo).
 * Si begin == end, el rango está vacío. Es la convención de C++ y de los
 * slices de Rust. sum_range({1, 2, 3}, que empieza en a y termina en a + 3)
 * == 6. */
long long sum_range(const int *begin, const int *end) {
    TODO();
}

/* Un puntero al primer elemento igual a `value` en [begin, end), o `end` si
 * no está (así "no encontrado" no necesita NULL). */
int *find_value(int *begin, int *end, int value) {
    TODO();
}

/* ── Ejercicio 4 ★★ ────────────────────────────────────────────────────────
 * Copiá `src` (con su '\0') en `dst` y devolvé dst, como strcpy. Hay una
 * versión clásica de una línea: while ((*d++ = *s++)) ; — explicá por qué
 * termina y por qué copia el '\0'. */
char *str_copy(char *dst, const char *src) {
    TODO();
}

/* Como strchr: un puntero a la primera aparición de `c` en `s`, o NULL. Si c
 * es '\0', devolvé un puntero al terminador. */
const char *str_find_char(const char *s, char c) {
    TODO();
}

/* ── Ejercicio 5 ★★ ────────────────────────────────────────────────────────
 * Como strstr: un puntero a la primera aparición de `needle` dentro de
 * `haystack`, o NULL. Si needle es "", devolvé haystack.
 * str_find("una banana", "nana") apunta a "nana" dentro de "una banana". */
const char *str_find(const char *haystack, const char *needle) {
    TODO();
}

/* ── Ejercicio 6 ★★ ────────────────────────────────────────────────────────
 * Sacá todas las apariciones de `value` en el lugar, conservando el orden de
 * los demás, con un puntero de lectura y otro de escritura. Devolvé cuántos
 * quedan: la resta entre el puntero de escritura y a. */
size_t remove_value(int *a, size_t n, int value) {
    TODO();
}

/* Recortá los espacios (' ', '\t', '\n') de los dos extremos SIN copiar:
 * escribí un '\0' después del último carácter que no es espacio y devolvé un
 * puntero al primero que no es espacio. Con "  hola mundo \n" devolvés un
 * puntero a "hola mundo". Si todo son espacios, devolvé un puntero a una
 * cadena vacía dentro de s. */
char *trim(char *s) {
    TODO();
}

/* ── Ejercicio 7 ★★ ────────────────────────────────────────────────────────
 * Matrices guardadas fila por fila en un arreglo plano: el elemento (i, j)
 * de una matriz de `cols` columnas está en m + i * cols + j.
 * - matrix_trace suma la diagonal de una matriz n × n. Pista: de un elemento
 *   de la diagonal al siguiente hay n + 1 posiciones.
 * - transpose escribe en dst (cols × rows) la traspuesta de src
 *   (rows × cols): el (i, j) de src va al (j, i) de dst. */
long long matrix_trace(const int *m, size_t n) {
    TODO();
}

void transpose(const int *src, int *dst, size_t rows, size_t cols) {
    TODO();
}

/* ── Ejercicio 8 ★★★ ───────────────────────────────────────────────────────
 * Copiá n BYTES de src a dst y devolvé dst. Con void * no se puede hacer
 * aritmética ni desreferenciar: convertí a unsigned char *.
 * - my_memcpy puede suponer que las regiones no se superponen.
 * - my_memmove tiene que funcionar aunque se superpongan: si dst está
 *   después de src y se pisan, hay que copiar de atrás hacia adelante.
 *   Dibujá "abcdef" moviendo 4 bytes una posición a la derecha. */
void *my_memcpy(void *dst, const void *src, size_t n) {
    TODO();
}

void *my_memmove(void *dst, const void *src, size_t n) {
    TODO();
}

/* ── Ejercicio 9 ★★★ ───────────────────────────────────────────────────────
 * Funciones que sirven para cualquier tipo: reciben el tamaño en bytes.
 * - generic_swap intercambia los `size` bytes de a y b, de a un byte.
 * - generic_reverse invierte un arreglo de n elementos de `size` bytes cada
 *   uno. El elemento i empieza en (unsigned char *)base + i * size. */
void generic_swap(void *a, void *b, size_t size) {
    TODO();
}

void generic_reverse(void *base, size_t n, size_t size) {
    TODO();
}

/* ── Ejercicio 10 ★★★ ──────────────────────────────────────────────────────
 * Ordená con inserción un arreglo de cualquier tipo, como qsort: `compare`
 * es un puntero a una función que recibe las DIRECCIONES de dos elementos y
 * devuelve < 0, 0 o > 0. El orden tiene que ser estable: con compare == 0,
 * los elementos conservan el orden original.
 * Pista: llevá cada elemento hacia atrás con generic_swap mientras el
 * anterior sea mayor. */
void generic_insertion_sort(void *base, size_t n, size_t size,
                            int (*compare)(const void *, const void *)) {
    TODO();
}

/* ── Ejercicio 11 ★★★ ──────────────────────────────────────────────────────
 * Partí `line` en el lugar: reemplazá cada separador por '\0' y guardá en
 * `fields` un puntero al principio de cada campo. Devolvé cuántos campos
 * guardaste. "ana,,bea" con ',' da {"ana", "", "bea"}.
 * Si hay más de `max` campos (max >= 1), guardá los primeros max - 1 y dejá
 * el resto, sin partir, en el último: "a,b,c,d" con max 2 da {"a", "b,c,d"}.
 * No reserves memoria: los campos apuntan dentro de `line`. */
size_t split_fields(char *line, char separator, char **fields, size_t max) {
    TODO();
}

/* ── Ejercicio 12 ★★★ ──────────────────────────────────────────────────────
 * Un lector de números que avanza un cursor. *cursor apunta a un texto.
 * Salteá espacios y tabs; después tiene que haber un '-' opcional y uno o más
 * dígitos. Si los hay, dejá el número en *out, avanzá *cursor justo después
 * del último dígito y devolvé true. Si no (fin del texto u otra cosa),
 * devolvé false sin mover *cursor. Los números entran en un int.
 * ¿Por qué el parámetro es const char ** y no const char *? */
bool next_int(const char **cursor, int *out) {
    TODO();
}

/* La suma de los enteros del texto, leyendo con next_int hasta que no haya
 * más: sum_ints("10 -3  7") == 14, sum_ints("1 2 x 3") == 3. */
long long sum_ints(const char *text) {
    TODO();
}
