#include "testkit.h"
#include <stdint.h>
#include "exercises.h"

static void ej1(void) {
    char buffer[8];
    copy_into(buffer, sizeof buffer, "hola");
    CHECK_STR(buffer, "hola");
    copy_into(buffer, sizeof buffer, "AAAAAAAAAAAAAAAA");
    CHECK_STR(buffer, "AAAAAAA");
    copy_into(buffer, sizeof buffer, "1234567");
    CHECK_STR(buffer, "1234567");
    copy_into(buffer, 1, "xyz");
    CHECK_STR(buffer, "");
}

static void ej2(void) {
    long before = tk_live_allocs();
    char *copy = duplicate("sur");
    CHECK_STR(copy, "sur");
    free(copy);
    copy = duplicate("");
    CHECK_STR(copy, "");
    free(copy);
    int *a = filled(4, 7);
    CHECK_INTS(a, 4, 7, 7, 7, 7);
    free(a);
    tk_fail_alloc(0);
    CHECK_NULL(duplicate("x"));
    tk_fail_alloc(0);
    CHECK_NULL(filled(3, 1));
    CHECK_NO_LEAKS(before);
}

static void ej3(void) {
    char out[3] = {'?', '?', '?'};
    make_initials("Ada", "Lovelace", out);
    CHECK_INT(out[2], '\0');
    CHECK_STR(out, "AL");
    make_initials("grace", "hopper", out);
    CHECK_STR(out, "gh");
}

static void ej4(void) {
    long before = tk_live_allocs();
    int *data = malloc(3 * sizeof *data);
    data[0] = 1, data[1] = 2, data[2] = 3;
    CHECK_INT(sum_then_release(data, 3), 6);
    CHECK_NO_LEAKS(before);

    Pair different = {malloc(4), malloc(4)};
    pair_free(&different);
    CHECK_NULL(different.first);
    CHECK_NULL(different.second);
    CHECK_NO_LEAKS(before);

    char *shared = malloc(4);
    Pair alias = {shared, shared};
    pair_free(&alias);
    CHECK_NULL(alias.first);
    CHECK_NULL(alias.second);
    CHECK_NO_LEAKS(before);

    Pair half = {malloc(4), NULL};
    pair_free(&half);
    CHECK_NO_LEAKS(before);
}

static void ej5(void) {
    long before = tk_live_allocs();
    char *trimmed = trim_left_copy("   hola mundo");
    CHECK_STR(trimmed, "hola mundo");
    free(trimmed);
    trimmed = trim_left_copy("hola");
    CHECK_STR(trimmed, "hola");
    free(trimmed);
    trimmed = trim_left_copy("   ");
    CHECK_STR(trimmed, "");
    free(trimmed);
    CHECK_NO_LEAKS(before);
}

static void ej6(void) {
    long before = tk_live_allocs();
    char *greeting = build_greeting("Ada");
    CHECK_STR(greeting, "Hola, Ada");
    free(greeting);
    CHECK_NO_LEAKS(before);
    greeting = build_greeting("");
    CHECK_STR(greeting, "Hola, ");
    free(greeting);
    CHECK_NO_LEAKS(before);
}

static void ej7(void) {
    long before = tk_live_allocs();
    int *counter = make_counter(5);
    CHECK_NOT_NULL(counter);
    if (counter != NULL) {
        *counter += 1;
        CHECK_INT(*counter, 6);
        free(counter);
    }
    CHECK_NO_LEAKS(before);

    int a[] = {3, -1, 0, 8, 2};
    tk_dirty_stack();
    CHECK_INT(count_positives(a, 5), 3);
    tk_dirty_stack();
    CHECK_INT(count_positives(a, 0), 0);
}

static void ej8(void) {
    long before = tk_live_allocs();
    char *text = NULL;
    size_t length = 0;
    const char *word = "hola";
    for (int i = 0; word[i] != '\0'; i++) CHECK(push_char(&text, &length, word[i]));
    CHECK_STR(text, "hola");
    CHECK_INT(length, 4);

    tk_fail_alloc(0);
    CHECK(!push_char(&text, &length, '!'));
    CHECK_STR(text, "hola");
    CHECK_INT(length, 4);
    CHECK(push_char(&text, &length, '!'));
    CHECK_STR(text, "hola!");
    free(text);
    CHECK_NO_LEAKS(before);
}

static void ej9(void) {
    char buffer[16] = "mundo";
    CHECK(insert_prefix(buffer, sizeof buffer, "hola "));
    CHECK_STR(buffer, "hola mundo");
    char small[8] = "abc";
    CHECK(!insert_prefix(small, sizeof small, "12345"));
    CHECK_STR(small, "abc");
    CHECK(insert_prefix(small, sizeof small, "1234"));
    CHECK_STR(small, "1234abc");
    CHECK(insert_prefix(small, sizeof small, ""));
    CHECK_STR(small, "1234abc");

    char out[16];
    CHECK(format_pair(out, sizeof out, "uno", "dos"));
    CHECK_STR(out, "uno dos");
    char tiny[8];
    CHECK(!format_pair(tiny, sizeof tiny, "0123456789", "ABC"));
    CHECK_STR(tiny, "0123456");
    CHECK(format_pair(tiny, sizeof tiny, "abc", "def"));
    CHECK_STR(tiny, "abc def");
}

static void ej10(void) {
    long before = tk_live_allocs();
    int *table = alloc_table(3, 4);
    CHECK_NOT_NULL(table);
    if (table != NULL) {
        bool zeros = true;
        for (int i = 0; i < 12; i++) zeros = zeros && table[i] == 0;
        CHECK(zeros);
    }
    free(table);
    table = alloc_table(SIZE_MAX / 2 + 1, 2);
    CHECK_NULL(table);
    free(table);
    table = alloc_table(SIZE_MAX / 8, 4);
    CHECK_NULL(table);
    free(table);
    CHECK_NO_LEAKS(before);

    char *text = alloc_text(10);
    CHECK_STR(text, "");
    free(text);
    text = alloc_text(0);
    CHECK_STR(text, "");
    free(text);
    CHECK_NULL(alloc_text(-5));
    tk_fail_alloc(0);
    CHECK_NULL(alloc_text(3));
    CHECK_NO_LEAKS(before);
}

static void ej11(void) {
    CHECK_INT(sum_to(0), 0);
    CHECK_INT(sum_to(10), 55);
    CHECK_INT(sum_to(10000000), 50000005000000LL);
}

TK_MAIN({"ej1 copy_into (bad1)", ej1},
        {"ej2 duplicate, filled (bad2)", ej2},
        {"ej3 make_initials (bad3)", ej3},
        {"ej4 sum_then_release, pair_free (bad6, bad7, bad20)", ej4},
        {"ej5 trim_left_copy (bad9)", ej5},
        {"ej6 build_greeting (bad8)", ej6},
        {"ej7 make_counter, count_positives (bad10, bad11)", ej7},
        {"ej8 push_char (bad13)", ej8},
        {"ej9 insert_prefix, format_pair (bad14, bad15)", ej9},
        {"ej10 alloc_table, alloc_text (bad4, bad5, bad12)", ej10},
        {"ej11 sum_to (bad16)", ej11})
