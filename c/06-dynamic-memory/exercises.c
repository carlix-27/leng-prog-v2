/* # 06 · Memoria dinámica
 *
 * malloc, calloc, realloc y free (clases C-01 y C-02, Memory-Managment,
 * Guía 1 y Guía 2). Reglas para todo el tema:
 *
 * - Toda reserva puede fallar y devolver NULL. Las pruebas lo simulan: si
 *   falla, tu función tiene que devolver NULL (o false) y liberar lo que
 *   hubiera reservado hasta ese momento.
 * - Cuando una función devuelve memoria nueva, quien llama es el dueño y la
 *   libera con free (o con la función de liberar que se indique).
 * - Las pruebas cuentan los bloques: si queda alguno sin liberar, el
 *   ejercicio aparece como [MEMORIA].
 *
 *     .\test.ps1 06-dynamic-memory
 *     .\test.ps1 06-dynamic-memory ej7
 */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "exercises.h"
#include "todo.h"

/* ── Ejercicio 1 ★ ─────────────────────────────────────────────────────────
 * Reservá un arreglo de n enteros, todos con `value` (es el createArray de la
 * clase). Si n <= 0 o la reserva falla, devolvé NULL.
 * Usá el idioma `malloc(n * sizeof *p)`: ¿por qué es mejor que sizeof(int)? */
int *create_array(int n, int value) {
    TODO();
}

/* Un arreglo dinámico con los primeros n números pares: 0, 2, 4, ...
 * (Guía 1, "Crear arreglo dinámico"). Mismas reglas que create_array. */
int *even_numbers(int n) {
    TODO();
}

/* ── Ejercicio 2 ★ ─────────────────────────────────────────────────────────
 * Una copia nueva de `s` (strdup no es parte de C11). Si s es NULL o falla la
 * reserva, NULL. ¿Cuántos bytes hay que reservar para "sur"? */
char *my_strdup(const char *s) {
    TODO();
}

/* ── Ejercicio 3 ★★ ────────────────────────────────────────────────────────
 * Concatená dos cadenas en una cadena nueva (Guía 2). Casos borde: NULL
 * cuenta como cadena vacía, así que concat(NULL, NULL) devuelve "" (una
 * cadena vacía reservada, que quien llama libera). NULL sólo si falla la
 * reserva. Las originales no cambian. */
char *concat(const char *a, const char *b) {
    TODO();
}

/* ── Ejercicio 4 ★★ ────────────────────────────────────────────────────────
 * Agrandá con realloc un arreglo de old_n enteros a new_n (new_n >= old_n),
 * conservando los valores y llenando los lugares nuevos con `fill` (Guía 2).
 * `a` puede ser NULL si old_n == 0. Devolvé el puntero al arreglo agrandado.
 *
 * Si falla, devolvé NULL: el arreglo original sigue siendo válido y sigue
 * siendo de quien llama. Si new_n * sizeof(int) no entra en un size_t,
 * devolvé NULL sin llamar a realloc.
 * ¿Por qué `a = realloc(a, ...)` es un error? */
int *grow_array(int *a, size_t old_n, size_t new_n, int fill) {
    TODO();
}

/* ── Ejercicio 5 ★★ ────────────────────────────────────────────────────────
 * `s` repetida `times` veces: repeat("ab", 3) == "ababab". Si times <= 0,
 * devolvé "" (reservada). Calculá el tamaño una vez y reservá una sola vez. */
char *repeat(const char *s, int times) {
    TODO();
}

/* Las n cadenas unidas con `separator` entre cada par:
 * join({"a", "b", "c"}, 3, ", ") == "a, b, c". Si n == 0, "". */
char *join(const char *parts[], int n, const char *separator) {
    TODO();
}

/* ── Ejercicio 6 ★★ ────────────────────────────────────────────────────────
 * Una matriz de rows × cols enteros en cero, como un arreglo de punteros a
 * filas: matrix[i][j]. Si rows o cols es <= 0, NULL. Si falla una reserva a
 * mitad de camino, liberá las filas que ya habías reservado y el arreglo de
 * filas antes de devolver NULL. calloc reserva y pone en cero. */
int **make_matrix(int rows, int cols) {
    TODO();
}

/* Liberá todo lo que reservó make_matrix. Con NULL no hace nada.
 * ¿En qué orden hay que liberar? */
void free_matrix(int **matrix, int rows) {
    TODO();
}

/* ── Ejercicio 7 ★★★ ───────────────────────────────────────────────────────
 * Un vector que crece (como Vec en Rust o ArrayList en Java).
 * - vec_init deja el vector vacío: {NULL, 0, 0}.
 * - vec_push agrega al final. Si no hay lugar, la capacidad pasa de 0 a 4 y
 *   después se duplica. Si la reserva falla, devolvé false y dejá el vector
 *   EXACTAMENTE como estaba (datos, len y cap).
 * - vec_pop saca el último y lo deja en *out. Si está vacío, devuelve false y
 *   no toca *out.
 * - vec_free libera y deja el vector vacío, así se puede volver a usar (o
 *   liberar dos veces sin problema).
 * ¿Por qué duplicar la capacidad y no sumarle 1? */
void vec_init(IntVec *v) {
    TODO();
}

bool vec_push(IntVec *v, int x) {
    TODO();
}

bool vec_pop(IntVec *v, int *out) {
    TODO();
}

void vec_free(IntVec *v) {
    TODO();
}

/* ── Ejercicio 8 ★★★ ───────────────────────────────────────────────────────
 * Partí `s` en los pedazos que separa `separator`. Devolvé un arreglo nuevo
 * de cadenas nuevas y dejá la cantidad en *count.
 * split("a,b,,c", ',', &n) da {"a", "b", "", "c"} y n == 4.
 * split("", ',', &n) da {""} y n == 1: con k separadores hay k + 1 pedazos.
 * Si falla cualquier reserva, liberá todo lo reservado, devolvé NULL y no
 * modifiques *count. */
char **split(const char *s, char separator, int *count) {
    TODO();
}

/* Liberá cada cadena y después el arreglo. Con NULL no hace nada. */
void free_strings(char **parts, int count) {
    TODO();
}

/* ── Ejercicio 9 ★★★ ───────────────────────────────────────────────────────
 * Leé una línea de `in`, de cualquier largo, y devolvela en una cadena nueva
 * SIN el '\n'. Si se termina el archivo antes de leer algún carácter,
 * devolvé NULL. Una línea vacía ("\n") da "".
 * Empezá con un buffer chico (por ejemplo 16 bytes) y duplicalo con realloc
 * cuando se llene. Si una reserva falla, liberá el buffer y devolvé NULL. */
char *read_line(FILE *in) {
    TODO();
}
