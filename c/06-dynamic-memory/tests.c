#include "testkit.h"
#include <stdint.h>
#include "exercises.h"

static void ej1(void) {
    long before = tk_live_allocs();
    int *a = create_array(3, 100);
    CHECK_INTS(a, 3, 100, 100, 100);
    free(a);
    int *evens = even_numbers(5);
    CHECK_INTS(evens, 5, 0, 2, 4, 6, 8);
    free(evens);
    CHECK_NULL(create_array(0, 1));
    CHECK_NULL(create_array(-4, 1));
    CHECK_NULL(even_numbers(0));

    tk_fail_alloc(0);
    CHECK_NULL(create_array(3, 1));
    tk_fail_alloc(0);
    CHECK_NULL(even_numbers(3));
    CHECK_NO_LEAKS(before);
}

static void ej2(void) {
    long before = tk_live_allocs();
    const char *original = "sur";
    char *copy = my_strdup(original);
    CHECK_STR(copy, "sur");
    CHECK(copy != original);
    if (copy) copy[0] = 'S';
    CHECK_STR(original, "sur");
    free(copy);
    char *empty = my_strdup("");
    CHECK_STR(empty, "");
    free(empty);
    CHECK_NULL(my_strdup(NULL));
    tk_fail_alloc(0);
    CHECK_NULL(my_strdup("hola"));
    CHECK_NO_LEAKS(before);
}

static void ej3(void) {
    long before = tk_live_allocs();
    char *both = concat("Hola, ", "mundo");
    CHECK_STR(both, "Hola, mundo");
    free(both);
    char *left = concat("solo", NULL);
    CHECK_STR(left, "solo");
    free(left);
    char *right = concat(NULL, "otra");
    CHECK_STR(right, "otra");
    free(right);
    char *none = concat(NULL, NULL);
    CHECK_STR(none, "");
    free(none);
    char *empty = concat("", "");
    CHECK_STR(empty, "");
    free(empty);
    tk_fail_alloc(0);
    CHECK_NULL(concat("a", "b"));
    CHECK_NO_LEAKS(before);
}

static void ej4(void) {
    long before = tk_live_allocs();
    int *a = malloc(3 * sizeof *a);
    a[0] = 1, a[1] = 2, a[2] = 3;
    int *grown = grow_array(a, 3, 6, -1);
    CHECK_INTS(grown, 6, 1, 2, 3, -1, -1, -1);
    if (grown) a = grown;

    tk_fail_alloc(0);
    CHECK_NULL(grow_array(a, 6, 100, 0));
    CHECK_INTS(a, 6, 1, 2, 3, -1, -1, -1); /* el original sigue intacto */

    CHECK_NULL(grow_array(a, 6, SIZE_MAX / 2, 0));
    CHECK_INTS(a, 6, 1, 2, 3, -1, -1, -1);
    free(a);

    int *fresh = grow_array(NULL, 0, 2, 7);
    CHECK_INTS(fresh, 2, 7, 7);
    free(fresh);
    CHECK_NO_LEAKS(before);
}

static void ej5(void) {
    long before = tk_live_allocs();
    char *r = repeat("ab", 3);
    CHECK_STR(r, "ababab");
    free(r);
    r = repeat("x", 1);
    CHECK_STR(r, "x");
    free(r);
    r = repeat("ab", 0);
    CHECK_STR(r, "");
    free(r);
    r = repeat("", 5);
    CHECK_STR(r, "");
    free(r);

    const char *words[] = {"a", "b", "c"};
    char *joined = join(words, 3, ", ");
    CHECK_STR(joined, "a, b, c");
    free(joined);
    joined = join(words, 1, ", ");
    CHECK_STR(joined, "a");
    free(joined);
    joined = join(words, 0, ", ");
    CHECK_STR(joined, "");
    free(joined);
    const char *parts[] = {"", "x", ""};
    joined = join(parts, 3, "-");
    CHECK_STR(joined, "-x-");
    free(joined);

    long calls = tk_alloc_count();
    r = repeat("abc", 1000);
    CHECK_INT(tk_alloc_count() - calls, 1);
    CHECK_INT(r ? (long)strlen(r) : -1, 3000);
    free(r);
    tk_fail_alloc(0);
    CHECK_NULL(repeat("a", 2));
    tk_fail_alloc(0);
    CHECK_NULL(join(words, 3, "+"));
    CHECK_NO_LEAKS(before);
}

static void ej6(void) {
    long before = tk_live_allocs();
    int **m = make_matrix(3, 4);
    CHECK_NOT_NULL(m);
    if (m) {
        bool zeros = true;
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 4; j++) zeros = zeros && m[i][j] == 0;
        CHECK(zeros);
        m[2][3] = 9;
        CHECK_INT(m[2][3], 9);
    }
    free_matrix(m, 3);
    CHECK_NULL(make_matrix(0, 3));
    CHECK_NULL(make_matrix(3, -1));
    free_matrix(NULL, 3);

    /* Falla cada una de las 4 reservas (el arreglo de filas y 3 filas). */
    for (long k = 0; k < 4; k++) {
        tk_fail_alloc(k);
        CHECK_NULL(make_matrix(3, 4));
        tk_fail_alloc_cancel();
        CHECK_NO_LEAKS(before);
    }
    CHECK_NO_LEAKS(before);
}

static void ej7(void) {
    long before = tk_live_allocs();
    IntVec v = {(int *)1, 99, 99};
    vec_init(&v);
    CHECK_NULL(v.data);
    CHECK_INT(v.len, 0);
    CHECK_INT(v.cap, 0);

    int caps[] = {4, 4, 4, 4, 8, 8, 8, 8, 16, 16};
    bool all_pushed = true, caps_ok = true;
    for (int i = 0; i < 10; i++) {
        all_pushed = vec_push(&v, i * 10) && all_pushed;
        caps_ok = caps_ok && v.cap == (size_t)caps[i];
    }
    CHECK(all_pushed);
    CHECK(caps_ok);
    CHECK_INT(v.len, 10);
    CHECK_INTS(v.data, 10, 0, 10, 20, 30, 40, 50, 60, 70, 80, 90);

    int out = -1;
    CHECK(vec_pop(&v, &out));
    CHECK_INT(out, 90);
    CHECK_INT(v.len, 9);

    /* Una falla de realloc deja todo como estaba. */
    while (v.len < v.cap) vec_push(&v, 1);
    int *data = v.data;
    size_t len = v.len, cap = v.cap;
    tk_fail_alloc(0);
    CHECK(!vec_push(&v, 5));
    CHECK_PTR(v.data, data);
    CHECK_INT(v.len, len);
    CHECK_INT(v.cap, cap);
    CHECK(vec_push(&v, 5));
    CHECK_INT(v.data[v.len - 1], 5);

    vec_free(&v);
    CHECK_NULL(v.data);
    CHECK_INT(v.len + v.cap, 0);
    out = 42;
    CHECK(!vec_pop(&v, &out));
    CHECK_INT(out, 42);
    vec_free(&v);

    tk_fail_alloc(0);
    CHECK(!vec_push(&v, 1));
    CHECK_NULL(v.data);
    CHECK_NO_LEAKS(before);
}

static void check_parts(char **parts, int count, const char *expected[], int expected_count,
                        int line) {
    tk_check_int(count, expected_count, "count", line);
    if (parts == NULL) {
        tk_check_ptr(parts, (void *)1, "split devolvió NULL", line);
        return;
    }
    for (int i = 0; i < count && i < expected_count; i++)
        tk_check_str(parts[i], expected[i], "parts[i]", line);
}

static void ej8(void) {
    long before = tk_live_allocs();
    int count = -1;
    char **parts = split("a,b,,c", ',', &count);
    check_parts(parts, count, (const char *[]){"a", "b", "", "c"}, 4, __LINE__);
    free_strings(parts, count);

    parts = split("", ',', &count);
    check_parts(parts, count, (const char *[]){""}, 1, __LINE__);
    free_strings(parts, count);

    parts = split("sin separador", ',', &count);
    check_parts(parts, count, (const char *[]){"sin separador"}, 1, __LINE__);
    free_strings(parts, count);

    parts = split(",x,", ',', &count);
    check_parts(parts, count, (const char *[]){"", "x", ""}, 3, __LINE__);
    free_strings(parts, count);

    parts = split("12:30:45", ':', &count);
    check_parts(parts, count, (const char *[]){"12", "30", "45"}, 3, __LINE__);
    free_strings(parts, count);
    free_strings(NULL, 0);
    CHECK_NO_LEAKS(before);

    /* Falla cada reserva, de a una: el arreglo y cada uno de los 3 pedazos. */
    for (long k = 0; k < 4; k++) {
        count = -1;
        tk_fail_alloc(k);
        CHECK_NULL(split("uno dos tres", ' ', &count));
        tk_fail_alloc_cancel();
        CHECK_INT(count, -1);
        CHECK_NO_LEAKS(before);
    }
}

static void ej9(void) {
    long before = tk_live_allocs();
    FILE *in = tk_input("primera\n\nuna linea bastante mas larga que dieciseis bytes\nfin");
    char *line = read_line(in);
    CHECK_STR(line, "primera");
    free(line);
    line = read_line(in);
    CHECK_STR(line, "");
    free(line);
    line = read_line(in);
    CHECK_STR(line, "una linea bastante mas larga que dieciseis bytes");
    free(line);
    line = read_line(in);
    CHECK_STR(line, "fin");
    free(line);
    CHECK_NULL(read_line(in));
    fclose(in);

    char long_text[1001];
    memset(long_text, 'x', 1000);
    long_text[1000] = '\0';
    in = tk_input(long_text);
    line = read_line(in);
    CHECK_INT(line ? (long)strlen(line) : -1, 1000);
    free(line);
    fclose(in);
    CHECK_NO_LEAKS(before);

    in = tk_input(long_text);
    tk_fail_alloc(2);
    CHECK_NULL(read_line(in));
    tk_fail_alloc_cancel();
    fclose(in);
    in = tk_input("hola\n");
    tk_fail_alloc(0);
    CHECK_NULL(read_line(in));
    fclose(in);
    CHECK_NO_LEAKS(before);
}

TK_MAIN({"ej1 create_array, even_numbers", ej1},
        {"ej2 my_strdup", ej2},
        {"ej3 concat", ej3},
        {"ej4 grow_array", ej4},
        {"ej5 repeat, join", ej5},
        {"ej6 make_matrix, free_matrix", ej6},
        {"ej7 vec_init, vec_push, vec_pop, vec_free", ej7},
        {"ej8 split, free_strings", ej8},
        {"ej9 read_line", ej9})
