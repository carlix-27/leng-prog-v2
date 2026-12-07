/* # 03 · Archivos y entrada/salida
 *
 * FILE *, fopen y fclose, lectura carácter por carácter con fgetc, y
 * fprintf/fscanf (segunda parte de la Guía 1). Casi todas las funciones
 * reciben un archivo ya abierto: con in = stdin y out = stdout son los
 * programas de consola que pide la guía.
 *
 *     .\test.ps1 03-files-io
 *     .\test.ps1 03-files-io ej5
 */
#include <ctype.h>
#include "exercises.h"
#include "todo.h"

/* ── Ejercicio 1 ★ ─────────────────────────────────────────────────────────
 * Contá cuántos caracteres (bytes) tiene el archivo, leyendo con fgetc hasta
 * EOF. ¿Por qué la variable que recibe fgetc tiene que ser int y no char? */
long count_chars(FILE *in) {
    TODO();
}

/* ── Ejercicio 2 ★ ─────────────────────────────────────────────────────────
 * Copiá todo `in` en `out` (Guía 1, "Imprimir archivo": con out = stdout se
 * imprime en pantalla). */
void copy_file(FILE *in, FILE *out) {
    TODO();
}

/* Cuántas líneas tiene el archivo. Ojo: la última línea puede no terminar en
 * '\n'. "a\nb\n" y "a\nb" tienen 2 líneas; "" tiene 0. */
long count_lines(FILE *in) {
    TODO();
}

/* ── Ejercicio 3 ★ ─────────────────────────────────────────────────────────
 * Contá saltos de línea, espacios y tabs (Guía 1): counts[0] para '\n',
 * counts[1] para ' ' y counts[2] para '\t'. */
void count_whitespace(FILE *in, long counts[3]) {
    TODO();
}

/* ── Ejercicio 4 ★★ ────────────────────────────────────────────────────────
 * Copiá `in` en `out` reemplazando cada secuencia de espacios ' ' por uno
 * solo (Guía 1). Lo demás, incluidos tabs y saltos de línea, queda igual.
 * Pista: acordate de cuál fue el último carácter que escribiste. */
void compact_spaces_file(FILE *in, FILE *out) {
    TODO();
}

/* ── Ejercicio 5 ★★ ────────────────────────────────────────────────────────
 * Por cada línea de `in`, escribí en `out` cuántas palabras tiene, una
 * cantidad por línea (Guía 1). Las palabras se separan con espacios o tabs.
 *
 *     Hola mundo              2
 *     Esto es un ejemplo  →   4
 *     C es divertido          3
 *
 * Una línea vacía da "0". Si la última línea no termina en '\n', igual
 * cuenta. Un archivo vacío no escribe nada. */
void words_per_line(FILE *in, FILE *out) {
    TODO();
}

/* ── Ejercicio 6 ★★ ────────────────────────────────────────────────────────
 * Ahora abrís vos los archivos. Escribí los `n` valores en el archivo
 * `path`, uno por línea ("%d\n"), reemplazando lo que hubiera. Devolvé false
 * si no se pudo abrir. No te olvides de fclose. */
bool write_numbers(const char *path, const int values[], int n) {
    TODO();
}

/* Leé enteros del archivo `path` y guardalos en `out`, como máximo `max`.
 * Devolvé cuántos leíste, o -1 si el archivo no se pudo abrir. */
int read_numbers(const char *path, int out[], int max) {
    TODO();
}

/* ── Ejercicio 7 ★★ ────────────────────────────────────────────────────────
 * Estadísticas de enteros (Guía 1). Leé enteros de `in` hasta EOF o hasta
 * algo que no sea un número, y escribí en `out`:
 *
 *     cantidad: 6
 *     promedio: 18.00
 *     máximo: 42
 *     mínimo: 4
 *
 * Si no hay ningún número, escribí "sin datos\n". Devolvé la cantidad.
 * No hace falta guardar los números: alcanza con ir acumulando. */
int stats_report(FILE *in, FILE *out) {
    TODO();
}

/* ── Ejercicio 8 ★★★ ───────────────────────────────────────────────────────
 * Histograma de longitudes de palabras (Guía 1).
 * - Una palabra es una secuencia de caracteres separada por espacios, tabs o
 *   saltos de línea.
 * - Su longitud es la cantidad de LETRAS que tiene: "mundo!" mide 5. Si no
 *   tiene ninguna letra ("--"), no cuenta.
 * - Las palabras de más de 15 letras se ignoran.
 * Escribí una línea por cada longitud que aparezca, de menor a mayor, con un
 * '#' por palabra. Para "Hola, mundo! C es divertido":
 *
 *     1 | #
 *     2 | #
 *     4 | #
 *     5 | #
 *     9 | # */
void word_length_histogram(FILE *in, FILE *out) {
    TODO();
}

/* ── Ejercicio 9 ★★★ ───────────────────────────────────────────────────────
 * Buscá la línea más larga (sin contar el '\n'; si hay empate, la primera).
 * Copiala en `out`, que tiene lugar para `size` bytes: si no entra, copiá los
 * primeros size - 1 caracteres. Siempre terminá `out` con '\0'.
 * Devolvé la longitud completa de esa línea, o -1 si el archivo está vacío.
 *
 * `in` es un archivo común, así que podés recorrerlo dos veces: la primera
 * para encontrar cuál es la línea y, después de rewind(in), la segunda para
 * copiarla. ¿Por qué no alcanza con un buffer fijo y fgets? */
long longest_line(FILE *in, char out[], int size) {
    TODO();
}
