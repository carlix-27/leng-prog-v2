/* Solución de referencia del examen 2 · Buffer de texto. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../exercises.h"

/* ── Ejercicio 1 ── */

void tb_init(TextBuffer *b) {
    b->data = NULL;
    b->len = 0;
    b->cap = 0;
}

const char *tb_text(const TextBuffer *b) {
    return b->data != NULL ? b->data : "";
}

bool tb_reserve(TextBuffer *b, size_t extra) {
    if (extra > SIZE_MAX - 1 - b->len) return false;
    size_t needed = b->len + extra + 1;
    if (needed <= b->cap) return true;
    size_t cap = b->cap == 0 ? 16 : b->cap;
    while (cap < needed) {
        if (cap > SIZE_MAX / 2) {
            cap = needed;
            break;
        }
        cap *= 2;
    }
    char *grown = realloc(b->data, cap);
    if (grown == NULL) return false;
    if (b->data == NULL) *grown = '\0';
    b->data = grown;
    b->cap = cap;
    return true;
}

bool tb_append(TextBuffer *b, const char *s) {
    return tb_insert(b, b->len, s);
}

void tb_free(TextBuffer *b) {
    free(b->data);
    tb_init(b);
}

/* ── Ejercicio 2 ── */

/* memmove: el tramo que se corre y su destino están en el mismo bloque y se
 * superponen. Se mueve también el '\0' (por eso el + 1). */
bool tb_insert(TextBuffer *b, size_t pos, const char *s) {
    if (pos > b->len) return false;
    size_t length = strlen(s);
    if (!tb_reserve(b, length)) return false;
    char *at = b->data + pos;
    memmove(at + length, at, b->len - pos + 1);
    memcpy(at, s, length);
    b->len += length;
    return true;
}

bool tb_erase(TextBuffer *b, size_t pos, size_t count) {
    if (pos > b->len) return false;
    if (count > b->len - pos) count = b->len - pos;
    if (count == 0) return true;
    char *at = b->data + pos;
    memmove(at, at + count, b->len - pos - count + 1);
    b->len -= count;
    return true;
}

/* ── Ejercicio 3 ── */

static size_t count_matches(const char *text, const char *from, size_t from_length) {
    size_t count = 0;
    for (const char *p = strstr(text, from); p != NULL; p = strstr(p + from_length, from))
        count++;
    return count;
}

long tb_replace_all(TextBuffer *b, const char *from, const char *to) {
    size_t from_length = strlen(from), to_length = strlen(to);
    if (from_length == 0 || b->data == NULL) return 0;
    size_t count = count_matches(b->data, from, from_length);
    if (count == 0) return 0;

    size_t new_length = b->len - count * from_length + count * to_length;
    char *result = malloc(new_length + 1);
    if (result == NULL) return -1;

    char *write = result;
    const char *read = b->data;
    for (const char *match = strstr(read, from); match != NULL; match = strstr(read, from)) {
        size_t before = (size_t)(match - read);
        memcpy(write, read, before);
        write += before;
        memcpy(write, to, to_length);
        write += to_length;
        read = match + from_length;
    }
    strcpy(write, read); /* el resto, con el '\0' */

    free(b->data);
    b->data = result;
    b->len = new_length;
    b->cap = new_length + 1;
    return (long)count;
}

/* ── Ejercicio 4 ── */

/* Se reserva ANTES de tocar el buffer: si la reserva falla, no hay nada que
 * deshacer. */
char *tb_take_line(TextBuffer *b) {
    if (b->len == 0) return NULL;
    const char *newline = memchr(b->data, '\n', b->len);
    size_t line_length = newline != NULL ? (size_t)(newline - b->data) : b->len;
    char *line = malloc(line_length + 1);
    if (line == NULL) return NULL;
    memcpy(line, b->data, line_length);
    line[line_length] = '\0';
    tb_erase(b, 0, newline != NULL ? line_length + 1 : line_length);
    return line;
}
