#include "testkit.h"
#include "exercises.h"

static void ej1(void) {
    int a[] = {1, 2, 3};
    FILE *out = tk_output();
    print_array(out, a, 3);
    CHECK_STR(tk_text(out), "[1, 2, 3]\n");
    out = tk_output();
    print_array(out, a + 1, 2);
    CHECK_STR(tk_text(out), "[2, 3]\n");
    out = tk_output();
    print_array(out, a, 0);
    CHECK_STR(tk_text(out), "[]\n");
    CHECK_INT(str_length("Hello"), 5);
    CHECK_INT(str_length(""), 0);
    CHECK_INT(str_length("Hello" + 2), 3);
}

static void ej2(void) {
    int a[] = {1, 2, 3, 4, 5};
    reverse_in_place(a, 5);
    CHECK_INTS(a, 5, 5, 4, 3, 2, 1);
    int b[] = {1, 2, 3, 4};
    reverse_in_place(b, 4);
    CHECK_INTS(b, 4, 4, 3, 2, 1);
    reverse_in_place(b + 1, 2);
    CHECK_INTS(b, 4, 4, 2, 3, 1);
    int one[] = {9};
    reverse_in_place(one, 1);
    CHECK_INTS(one, 1, 9);
    reverse_in_place(one, 0);
    CHECK_INTS(one, 1, 9);
}

static void ej3(void) {
    int a[] = {4, 7, 1, 7, 3};
    CHECK_INT(sum_range(a, a + 5), 22);
    CHECK_INT(sum_range(a + 1, a + 3), 8);
    CHECK_INT(sum_range(a + 2, a + 2), 0);
    CHECK_PTR(find_value(a, a + 5, 7), a + 1);
    CHECK_PTR(find_value(a + 2, a + 5, 7), a + 3);
    CHECK_PTR(find_value(a, a + 5, 9), a + 5);
    CHECK_PTR(find_value(a, a + 2, 1), a + 2);
    CHECK_PTR(find_value(a, a, 4), a);
}

static void ej4(void) {
    char buffer[16];
    CHECK_PTR(str_copy(buffer, "hola"), buffer);
    CHECK_STR(buffer, "hola");
    str_copy(buffer, "");
    CHECK_STR(buffer, "");
    char canary[8] = "xxxxxxx";
    str_copy(canary, "ab");
    CHECK_INT(canary[2], '\0');
    CHECK_INT(canary[3], 'x');

    const char *text = "banana";
    CHECK_PTR(str_find_char(text, 'n'), text + 2);
    CHECK_PTR(str_find_char(text, 'b'), text);
    CHECK_NULL(str_find_char(text, 'z'));
    CHECK_PTR(str_find_char(text, '\0'), text + 6);
    const char *empty = "";
    CHECK_PTR(str_find_char(empty, '\0'), empty);
}

static void ej5(void) {
    const char *text = "una banana";
    CHECK_PTR(str_find(text, "nana"), text + 6);
    CHECK_PTR(str_find(text, "ana"), text + 5);
    CHECK_PTR(str_find(text, "una"), text);
    CHECK_PTR(str_find(text, ""), text);
    CHECK_NULL(str_find(text, "anas"));
    CHECK_NULL(str_find(text, "bananas largas"));
    CHECK_NULL(str_find("", "a"));
    const char *repeated = "aaab";
    CHECK_PTR(str_find(repeated, "aab"), repeated + 1);
}

static void ej6(void) {
    int a[] = {7, 1, 7, 7, 2, 7};
    size_t kept = remove_value(a, 6, 7);
    CHECK_INT(kept, 2);
    CHECK_INTS(a, kept, 1, 2);
    int b[] = {1, 2, 3};
    CHECK_INT(remove_value(b, 3, 9), 3);
    CHECK_INTS(b, 3, 1, 2, 3);
    int c[] = {5, 5};
    CHECK_INT(remove_value(c, 2, 5), 0);
    CHECK_INT(remove_value(c, 0, 5), 0);

    char text[] = "  hola mundo \n";
    char *trimmed = trim(text);
    CHECK_PTR(trimmed, text + 2);
    CHECK_STR(trimmed, "hola mundo");
    char clean[] = "ya";
    CHECK_PTR(trim(clean), clean);
    CHECK_STR(clean, "ya");
    char spaces[] = " \t\n ";
    char *empty = trim(spaces);
    CHECK_STR(empty, "");
    CHECK(empty >= spaces && empty <= spaces + 4);
    char nothing[] = "";
    CHECK_STR(trim(nothing), "");
}

static void ej7(void) {
    int m[] = {1, 2, 3,
               4, 5, 6,
               7, 8, 9};
    CHECK_INT(matrix_trace(m, 3), 15);
    CHECK_INT(matrix_trace(m, 1), 1);
    int two[] = {2, 9,
                 9, 3};
    CHECK_INT(matrix_trace(two, 2), 5);

    int src[] = {1, 2, 3,
                 4, 5, 6};
    int dst[6] = {0};
    transpose(src, dst, 2, 3);
    CHECK_INTS(dst, 6, 1, 4, 2, 5, 3, 6);
    int row[] = {1, 2, 3};
    int column[3];
    transpose(row, column, 1, 3);
    CHECK_INTS(column, 3, 1, 2, 3);
}

static void ej8(void) {
    char dst[8] = "-------";
    CHECK_PTR(my_memcpy(dst, "abc", 3), dst);
    CHECK_STR(dst, "abc----");
    int numbers[3] = {0};
    int source[3] = {10, -20, 300000};
    my_memcpy(numbers, source, sizeof numbers);
    CHECK_INTS(numbers, 3, 10, -20, 300000);

    char right[] = "abcdef";
    CHECK_PTR(my_memmove(right + 1, right, 4), right + 1);
    CHECK_STR(right, "aabcdf");
    char left[] = "abcdef";
    my_memmove(left, left + 2, 4);
    CHECK_STR(left, "cdefef");
    char same[] = "abc";
    my_memmove(same, same, 3);
    CHECK_STR(same, "abc");
    int shift[] = {1, 2, 3, 4, 5};
    my_memmove(shift + 1, shift, 4 * sizeof *shift);
    CHECK_INTS(shift, 5, 1, 1, 2, 3, 4);
}

typedef struct {
    char name[8];
    int age;
} Pet;

static void ej9(void) {
    int x = 1, y = 2;
    generic_swap(&x, &y, sizeof x);
    CHECK_INT(x, 2);
    CHECK_INT(y, 1);
    double d1 = 1.5, d2 = -2.25;
    generic_swap(&d1, &d2, sizeof d1);
    CHECK_DBL(d1, -2.25);
    CHECK_DBL(d2, 1.5);
    Pet a = {"Toby", 3}, b = {"Luna", 7};
    generic_swap(&a, &b, sizeof a);
    CHECK_STR(a.name, "Luna");
    CHECK_INT(a.age, 7);
    CHECK_STR(b.name, "Toby");

    int numbers[] = {1, 2, 3, 4, 5};
    generic_reverse(numbers, 5, sizeof *numbers);
    CHECK_INTS(numbers, 5, 5, 4, 3, 2, 1);
    char letters[] = "abcd";
    generic_reverse(letters, 4, 1);
    CHECK_STR(letters, "dcba");
    Pet pets[] = {{"A", 1}, {"B", 2}, {"C", 3}};
    generic_reverse(pets, 3, sizeof *pets);
    CHECK_STR(pets[0].name, "C");
    CHECK_STR(pets[2].name, "A");
    CHECK_INT(pets[1].age, 2);
    generic_reverse(pets, 0, sizeof *pets);
    CHECK_STR(pets[0].name, "C");
}

static int compare_ints(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

static int compare_strings(const void *a, const void *b) {
    return strcmp(*(const char *const *)a, *(const char *const *)b);
}

static int compare_pet_age(const void *a, const void *b) {
    return compare_ints(&((const Pet *)a)->age, &((const Pet *)b)->age);
}

static void ej10(void) {
    int numbers[] = {5, -2, 9, 0, 5, 1};
    generic_insertion_sort(numbers, 6, sizeof *numbers, compare_ints);
    CHECK_INTS(numbers, 6, -2, 0, 1, 5, 5, 9);

    const char *words[] = {"pera", "banana", "uva", "manzana"};
    generic_insertion_sort(words, 4, sizeof *words, compare_strings);
    CHECK_STR(words[0], "banana");
    CHECK_STR(words[1], "manzana");
    CHECK_STR(words[2], "pera");
    CHECK_STR(words[3], "uva");

    Pet pets[] = {{"Toby", 3}, {"Luna", 1}, {"Kira", 3}, {"Rex", 1}, {"Coco", 2}};
    generic_insertion_sort(pets, 5, sizeof *pets, compare_pet_age);
    const char *expected[] = {"Luna", "Rex", "Coco", "Toby", "Kira"};
    for (int i = 0; i < 5; i++) CHECK_STR(pets[i].name, expected[i]);

    int one[] = {3};
    generic_insertion_sort(one, 1, sizeof *one, compare_ints);
    generic_insertion_sort(one, 0, sizeof *one, compare_ints);
    CHECK_INTS(one, 1, 3);
}

static void ej11(void) {
    char line[] = "ana,,bea";
    char *fields[5];
    size_t count = split_fields(line, ',', fields, 5);
    CHECK_INT(count, 3);
    if (count == 3) {
        CHECK_STR(fields[0], "ana");
        CHECK_STR(fields[1], "");
        CHECK_STR(fields[2], "bea");
        CHECK_PTR(fields[2], line + 5);
    }

    char rest[] = "a,b,c,d";
    count = split_fields(rest, ',', fields, 2);
    CHECK_INT(count, 2);
    if (count == 2) {
        CHECK_STR(fields[0], "a");
        CHECK_STR(fields[1], "b,c,d");
    }

    char single[] = "sin separador";
    CHECK_INT(split_fields(single, ',', fields, 5), 1);
    CHECK_PTR(fields[0], single);
    char empty[] = "";
    CHECK_INT(split_fields(empty, ',', fields, 5), 1);
    CHECK_STR(fields[0], "");
    char csv[] = "12:30:45";
    CHECK_INT(split_fields(csv, ':', fields, 1), 1);
    CHECK_STR(fields[0], "12:30:45");
}

static void ej12(void) {
    const char *text = "  42 -7x";
    const char *cursor = text;
    int value = 0;
    CHECK(next_int(&cursor, &value));
    CHECK_INT(value, 42);
    CHECK_PTR(cursor, text + 4);
    CHECK(next_int(&cursor, &value));
    CHECK_INT(value, -7);
    CHECK_PTR(cursor, text + 7);
    value = 99;
    CHECK(!next_int(&cursor, &value));
    CHECK_PTR(cursor, text + 7);
    CHECK_INT(value, 99);

    const char *dash = " - 3";
    cursor = dash;
    CHECK(!next_int(&cursor, &value));
    CHECK_PTR(cursor, dash);
    cursor = "";
    CHECK(!next_int(&cursor, &value));

    CHECK_INT(sum_ints("10 -3  7"), 14);
    CHECK_INT(sum_ints("1 2 x 3"), 3);
    CHECK_INT(sum_ints(""), 0);
    CHECK_INT(sum_ints("\t5\t5"), 10);
}

TK_MAIN({"ej1 print_array, str_length", ej1},
        {"ej2 reverse_in_place", ej2},
        {"ej3 sum_range, find_value", ej3},
        {"ej4 str_copy, str_find_char", ej4},
        {"ej5 str_find", ej5},
        {"ej6 remove_value, trim", ej6},
        {"ej7 matrix_trace, transpose", ej7},
        {"ej8 my_memcpy, my_memmove", ej8},
        {"ej9 generic_swap, generic_reverse", ej9},
        {"ej10 generic_insertion_sort", ej10},
        {"ej11 split_fields", ej11},
        {"ej12 next_int, sum_ints", ej12})
