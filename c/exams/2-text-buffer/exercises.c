/* # Examen 2 · Buffer de texto (2 h 30 min)
 *
 * Un editor guarda el texto en un TextBuffer (exercises.h): un bloque del
 * heap que crece cuando hace falta. Combina memoria dinámica, cadenas y
 * aritmética de punteros.
 *
 * Toda reserva puede fallar: si falla, el buffer queda exactamente como
 * estaba (mismo data, len, cap y contenido).
 *
 *     .\test.ps1 exams/2-text-buffer
 *     .\test.ps1 exams/2-text-buffer ej3
 */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "exercises.h"
#include "todo.h"

/* ── Ejercicio 1 (25 pts) ──────────────────────────────────────────────────
 * - tb_init deja el buffer vacío: {NULL, 0, 0}.
 * - tb_text devuelve el texto, o "" si data es NULL.
 * - tb_reserve garantiza lugar para `extra` caracteres más (además de los
 *   len actuales y el '\0'). Si ya hay lugar, no hace nada. Si no, la nueva
 *   capacidad es la actual duplicada (empezando en 16) hasta que alcance, y
 *   se pide con realloc. Si la reserva falla, o si len + extra + 1 no entra
 *   en un size_t, devuelve false sin cambiar nada. Al pasar de NULL a un
 *   bloque, el bloque tiene que quedar con '\0'.
 * - tb_append agrega `s` al final (usá tb_reserve).
 * - tb_free libera y deja el buffer vacío. */
void tb_init(TextBuffer *b) {
    TODO();
}

const char *tb_text(const TextBuffer *b) {
    TODO();
}

bool tb_reserve(TextBuffer *b, size_t extra) {
    TODO();
}

bool tb_append(TextBuffer *b, const char *s) {
    TODO();
}

void tb_free(TextBuffer *b) {
    TODO();
}

/* ── Ejercicio 2 (20 pts) ──────────────────────────────────────────────────
 * - tb_insert inserta `s` en la posición `pos` (0 <= pos <= len): "hola
 *   mundo" con pos 5 y "lindo " queda "hola lindo mundo". Si pos > len,
 *   devuelve false sin cambiar nada.
 * - tb_erase borra `count` caracteres desde `pos`. Si no hay tantos, borra
 *   hasta el final. Si pos > len, devuelve false. No reserva memoria.
 * Las dos corren el resto del texto dentro del mismo bloque: ¿memcpy o
 * memmove? */
bool tb_insert(TextBuffer *b, size_t pos, const char *s) {
    TODO();
}

bool tb_erase(TextBuffer *b, size_t pos, size_t count) {
    TODO();
}

/* ── Ejercicio 3 (20 pts) ──────────────────────────────────────────────────
 * Reemplazá todas las apariciones de `from` por `to`, de izquierda a derecha
 * y sin superposiciones ("aaa" con "aa" → "b" da "ba"). Devolvé cuántos
 * reemplazos hiciste.
 * - Si `from` es "" o no aparece, devolvé 0 sin cambiar nada.
 * - Contá primero, reservá un bloque nuevo del tamaño justo (más el '\0') y
 *   armá ahí el resultado. Después liberá el bloque viejo.
 * - Si la reserva falla, devolvé -1 sin cambiar nada. */
long tb_replace_all(TextBuffer *b, const char *from, const char *to) {
    TODO();
}

/* ── Ejercicio 4 (15 pts) ──────────────────────────────────────────────────
 * Sacá la primera línea del buffer y devolvela en una cadena nueva, sin el
 * '\n'. La línea y su '\n' desaparecen del buffer, y el resto queda al
 * principio. Si el buffer está vacío, devolvé NULL. Si no hay '\n', la línea
 * es todo el texto. Si la reserva falla, devolvé NULL sin cambiar nada.
 * Con "uno\ndos\n": devuelve "uno" y el buffer queda "dos\n". */
char *tb_take_line(TextBuffer *b) {
    TODO();
}
