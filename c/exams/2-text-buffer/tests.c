#include <stdint.h>
#include "testkit.h"
#include "exercises.h"

/* Arma un buffer sin usar las funciones del examen, así cada ejercicio se
 * prueba por separado. */
static TextBuffer make(const char *text, size_t cap) {
    TextBuffer b = {malloc(cap), strlen(text), cap};
    strcpy(b.data, text);
    return b;
}

static void drop(TextBuffer *b) {
    free(b->data);
    b->data = NULL;
    b->len = b->cap = 0;
}

static const char *text_of(const TextBuffer *b) {
    return b->data != NULL ? b->data : "";
}

/* El texto, len coherente con el texto y el '\0' dentro de la capacidad. */
#define CHECK_BUF(b, expected)                              \
    do {                                                    \
        CHECK_STR(text_of(&(b)), expected);                 \
        CHECK_INT((b).len, strlen(expected));               \
        CHECK((b).data == NULL || (b).len + 1 <= (b).cap);  \
    } while (0)

static void ej1(void) {
    long before = tk_live_allocs();
    TextBuffer b = {(char *)1, 7, 9};
    tb_init(&b);
    CHECK_NULL(b.data);
    CHECK_INT(b.len + b.cap, 0);
    CHECK_STR(tb_text(&b), "");

    CHECK(tb_reserve(&b, 0));
    CHECK_NOT_NULL(b.data);
    CHECK_INT(b.cap, 16);
    CHECK_STR(tb_text(&b), "");
    drop(&b);
    CHECK(tb_reserve(&b, 20));
    CHECK_INT(b.cap, 32);
    CHECK_STR(text_of(&b), "");
    drop(&b);

    tk_fail_alloc(0);
    CHECK(!tb_reserve(&b, 5));
    tk_fail_alloc_cancel();
    CHECK_NULL(b.data);
    CHECK_INT(b.cap, 0);

    b = make("hola", 8);
    char *original = b.data;
    CHECK(tb_reserve(&b, 3));
    CHECK_PTR(b.data, original);
    CHECK_INT(b.cap, 8);
    CHECK(tb_reserve(&b, 4));
    CHECK_INT(b.cap, 16);
    CHECK(tb_reserve(&b, 30));
    CHECK_INT(b.cap, 64);
    CHECK_BUF(b, "hola");
    original = b.data;
    tk_fail_alloc(0);
    CHECK(!tb_reserve(&b, 100));
    tk_fail_alloc_cancel();
    CHECK_PTR(b.data, original);
    CHECK_INT(b.cap, 64);
    CHECK(!tb_reserve(&b, SIZE_MAX));
    CHECK(!tb_reserve(&b, SIZE_MAX - 4));
    CHECK_BUF(b, "hola");
    drop(&b);

    tb_init(&b);
    CHECK(tb_append(&b, "hola"));
    CHECK(tb_append(&b, ""));
    CHECK(tb_append(&b, " mundo"));
    CHECK_BUF(b, "hola mundo");
    CHECK_INT(b.cap, 16);
    CHECK(tb_append(&b, ", que tal estas hoy"));
    CHECK_BUF(b, "hola mundo, que tal estas hoy");
    CHECK_INT(b.cap, 32);
    CHECK_STR(tb_text(&b), "hola mundo, que tal estas hoy");
    tb_free(&b);
    CHECK_NULL(b.data);
    CHECK_INT(b.len + b.cap, 0);
    tb_free(&b);

    b = make("abc", 4);
    original = b.data;
    tk_fail_alloc(0);
    CHECK(!tb_append(&b, "d"));
    tk_fail_alloc_cancel();
    CHECK_PTR(b.data, original);
    CHECK_INT(b.cap, 4);
    CHECK_BUF(b, "abc");
    drop(&b);
    CHECK_NO_LEAKS(before);
}

static void ej2(void) {
    long before = tk_live_allocs();
    TextBuffer b = make("hola mundo", 11);
    CHECK(tb_insert(&b, 5, "lindo "));
    CHECK_BUF(b, "hola lindo mundo");
    CHECK(tb_insert(&b, 0, "> "));
    CHECK_BUF(b, "> hola lindo mundo");
    CHECK(tb_insert(&b, b.len, "!"));
    CHECK_BUF(b, "> hola lindo mundo!");
    CHECK(tb_insert(&b, 3, ""));
    CHECK_BUF(b, "> hola lindo mundo!");
    CHECK(!tb_insert(&b, 20, "x"));
    CHECK_BUF(b, "> hola lindo mundo!");
    drop(&b);

    CHECK(tb_insert(&b, 0, "x"));
    CHECK_BUF(b, "x");
    drop(&b);

    b = make("abc", 4);
    char *original = b.data;
    tk_fail_alloc(0);
    CHECK(!tb_insert(&b, 1, "zz"));
    tk_fail_alloc_cancel();
    CHECK_PTR(b.data, original);
    CHECK_INT(b.cap, 4);
    CHECK_BUF(b, "abc");
    drop(&b);

    b = make("hola lindo mundo", 17);
    long calls = tk_alloc_count();
    CHECK(tb_erase(&b, 5, 6));
    CHECK_BUF(b, "hola mundo");
    CHECK(tb_erase(&b, 4, 100));
    CHECK_BUF(b, "hola");
    CHECK(tb_erase(&b, 1, 0));
    CHECK(tb_erase(&b, 4, 1));
    CHECK_BUF(b, "hola");
    CHECK(!tb_erase(&b, 5, 1));
    CHECK(tb_erase(&b, 0, 1));
    CHECK_BUF(b, "ola");
    CHECK(tb_erase(&b, 0, 3));
    CHECK_BUF(b, "");
    CHECK_INT(b.cap, 17);
    CHECK_INT(tk_alloc_count() - calls, 0);
    drop(&b);
    CHECK(tb_erase(&b, 0, 0));
    CHECK_NO_LEAKS(before);
}

static void ej3(void) {
    long before = tk_live_allocs();
    TextBuffer b = make("el gato y el perro", 64);
    CHECK_INT(tb_replace_all(&b, "el", "un"), 2);
    CHECK_BUF(b, "un gato y un perro");
    CHECK_INT(b.cap, b.len + 1);
    drop(&b);

    b = make("a-b-c", 6);
    CHECK_INT(tb_replace_all(&b, "-", " - "), 2);
    CHECK_BUF(b, "a - b - c");
    CHECK_INT(b.cap, 10);
    drop(&b);

    b = make("aaa", 4);
    CHECK_INT(tb_replace_all(&b, "aa", "b"), 1);
    CHECK_BUF(b, "ba");
    drop(&b);

    b = make("banana", 7);
    CHECK_INT(tb_replace_all(&b, "an", ""), 2);
    CHECK_BUF(b, "ba");
    drop(&b);

    b = make("ab", 3);
    CHECK_INT(tb_replace_all(&b, "a", "aa"), 1);
    CHECK_BUF(b, "aab");
    drop(&b);

    b = make("hola", 5);
    char *original = b.data;
    CHECK_INT(tb_replace_all(&b, "x", "y"), 0);
    CHECK_INT(tb_replace_all(&b, "", "y"), 0);
    CHECK_PTR(b.data, original);
    CHECK_BUF(b, "hola");
    tk_fail_alloc(0);
    CHECK_INT(tb_replace_all(&b, "o", "00"), -1);
    tk_fail_alloc_cancel();
    CHECK_PTR(b.data, original);
    CHECK_INT(b.cap, 5);
    CHECK_BUF(b, "hola");
    drop(&b);

    CHECK_INT(tb_replace_all(&b, "a", "b"), 0);
    CHECK_NULL(b.data);
    CHECK_NO_LEAKS(before);
}

static void ej4(void) {
    long before = tk_live_allocs();
    TextBuffer b = make("uno\ndos\n", 16);
    char *line = tb_take_line(&b);
    CHECK_STR(line, "uno");
    CHECK_BUF(b, "dos\n");
    free(line);
    line = tb_take_line(&b);
    CHECK_STR(line, "dos");
    CHECK_BUF(b, "");
    free(line);
    CHECK_NULL(tb_take_line(&b));
    drop(&b);
    CHECK_NULL(tb_take_line(&b));

    b = make("\nfin", 5);
    line = tb_take_line(&b);
    CHECK_STR(line, "");
    CHECK_BUF(b, "fin");
    free(line);
    line = tb_take_line(&b);
    CHECK_STR(line, "fin");
    CHECK_BUF(b, "");
    free(line);
    drop(&b);

    b = make("uno\ndos", 8);
    char *original = b.data;
    tk_fail_alloc(0);
    CHECK_NULL(tb_take_line(&b));
    tk_fail_alloc_cancel();
    CHECK_PTR(b.data, original);
    CHECK_BUF(b, "uno\ndos");
    drop(&b);
    CHECK_NO_LEAKS(before);
}

TK_MAIN({"ej1 tb_init, tb_text, tb_reserve, tb_append, tb_free", ej1},
        {"ej2 tb_insert, tb_erase", ej2},
        {"ej3 tb_replace_all", ej3},
        {"ej4 tb_take_line", ej4})
