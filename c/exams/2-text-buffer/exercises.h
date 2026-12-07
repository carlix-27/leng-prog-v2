/* Examen 2 · Buffer de texto. La consigna está en ../README.md y en exercises.c. */
#ifndef EXERCISES_H
#define EXERCISES_H

#include <stdbool.h>
#include <stddef.h>

/* Un texto que crece, como el de un editor.
 * - Vacío: {NULL, 0, 0}.
 * - Si data no es NULL: tiene lugar para `cap` bytes, los primeros `len` son
 *   el texto y data[len] es '\0'. Por eso siempre len + 1 <= cap. */
typedef struct {
    char *data;
    size_t len;
    size_t cap;
} TextBuffer;

/* Ejercicio 1 */
void tb_init(TextBuffer *b);
const char *tb_text(const TextBuffer *b);
bool tb_reserve(TextBuffer *b, size_t extra);
bool tb_append(TextBuffer *b, const char *s);
void tb_free(TextBuffer *b);

/* Ejercicio 2 */
bool tb_insert(TextBuffer *b, size_t pos, const char *s);
bool tb_erase(TextBuffer *b, size_t pos, size_t count);

/* Ejercicio 3 */
long tb_replace_all(TextBuffer *b, const char *from, const char *to);

/* Ejercicio 4 */
char *tb_take_line(TextBuffer *b);

#endif
