#include "testkit.h"
#include <limits.h>
#include "exercises.h"

static void ej1(void) {
    int x = 1, y = 2;
    swap(&x, &y);
    CHECK_INT(x, 2);
    CHECK_INT(y, 1);
    swap(&x, &x);
    CHECK_INT(x, 2);
    int a[] = {10, 20, 30};
    swap(&a[0], &a[2]);
    CHECK_INTS(a, 3, 30, 20, 10);
}

static void ej2(void) {
    int x = 5;
    increment_by(&x, 10);
    CHECK_INT(x, 15);
    increment_by(&x, -20);
    CHECK_INT(x, -5);

    int a[] = {4, -2, 9, 0, 3};
    int min = 99, max = -99;
    min_max(a, 5, &min, &max);
    CHECK_INT(min, -2);
    CHECK_INT(max, 9);
    int ends[] = {5, 1, 2, 8};
    min_max(ends, 4, &min, &max);
    CHECK_INT(min, 1);
    CHECK_INT(max, 8);
    int decreasing[] = {3, 2, -6};
    min_max(decreasing, 3, &min, &max);
    CHECK_INT(min, -6);
    CHECK_INT(max, 3);
    int one[] = {7};
    min_max(one, 1, &min, &max);
    CHECK_INT(min, 7);
    CHECK_INT(max, 7);
}

static void ej3(void) {
    int q = 0, r = 0;
    CHECK(divide(17, 5, &q, &r));
    CHECK_INT(q, 3);
    CHECK_INT(r, 2);
    CHECK(divide(-7, 2, &q, &r));
    CHECK_INT(q, -3);
    CHECK_INT(r, -1);
    q = r = 99;
    CHECK(!divide(4, 0, &q, &r));
    CHECK_INT(q, 99);
    CHECK_INT(r, 99);
    CHECK(divide(9, 4, &q, NULL));
    CHECK_INT(q, 2);
    CHECK(divide(9, 4, NULL, &r));
    CHECK_INT(r, 1);
    CHECK(divide(1, 1, NULL, NULL));
}

static void ej4(void) {
    int orders[6][3] = {{1, 2, 3}, {1, 3, 2}, {2, 1, 3}, {2, 3, 1}, {3, 1, 2}, {3, 2, 1}};
    for (int i = 0; i < 6; i++) {
        int x = orders[i][0], y = orders[i][1], z = orders[i][2];
        sort3(&x, &y, &z);
        int got[] = {x, y, z};
        CHECK_INTS(got, 3, 1, 2, 3);
    }
    int x = 5, y = -1, z = 5;
    sort3(&x, &y, &z);
    int got[] = {x, y, z};
    CHECK_INTS(got, 3, -1, 5, 5);
}

static void ej5(void) {
    int a[] = {4, 7, 1, 7, 3};
    CHECK_PTR(find_first(a, 5, 7), &a[1]);
    CHECK_PTR(find_first(a, 5, 4), &a[0]);
    CHECK_NULL(find_first(a, 5, 9));
    CHECK_NULL(find_first(a, 0, 4));
    int *p = find_first(a, 5, 1);
    if (p) *p = 100;
    CHECK_INTS(a, 5, 4, 7, 100, 7, 3);

    int b[] = {4, 9, 1, 9};
    CHECK_PTR(max_element(b, 4), &b[1]);
    CHECK_NULL(max_element(b, 0));
    int negatives[] = {-5, -2, -8};
    CHECK_PTR(max_element(negatives, 3), &negatives[1]);
    int increasing[] = {1, 2, 3};
    CHECK_PTR(max_element(increasing, 3), &increasing[2]);
    p = max_element(b, 4);
    if (p) *p = 0;
    CHECK_INTS(b, 4, 4, 0, 1, 9);
}

static void ej6(void) {
    int x = 1, y = 2;
    int *p = &x, *q = &y;
    swap_pointers(&p, &q);
    CHECK_PTR(p, &y);
    CHECK_PTR(q, &x);
    CHECK_INT(x, 1);
    CHECK_INT(y, 2);

    int *larger = NULL;
    point_to_larger(&larger, &x, &y);
    CHECK_PTR(larger, &y);
    x = 10;
    point_to_larger(&larger, &x, &y);
    CHECK_PTR(larger, &x);
    y = 10;
    point_to_larger(&larger, &x, &y);
    CHECK_PTR(larger, &x);
    CHECK_INT(x, 10);
}

static void ej7(void) {
    int h = 23, m = 50;
    add_minutes(&h, &m, 20);
    CHECK_INT(h, 0);
    CHECK_INT(m, 10);
    add_minutes(&h, &m, -20);
    CHECK_INT(h, 23);
    CHECK_INT(m, 50);
    h = 10, m = 0;
    add_minutes(&h, &m, 1440 * 3 + 1);
    CHECK_INT(h, 10);
    CHECK_INT(m, 1);
    h = 1, m = 0;
    add_minutes(&h, &m, -1500);
    CHECK_INT(h, 0);
    CHECK_INT(m, 0);
    h = 8, m = 30;
    add_minutes(&h, &m, 0);
    CHECK_INT(h, 8);
    CHECK_INT(m, 30);
}

static void ej8(void) {
    int value = 0;
    CHECK(str_to_int("123", &value));
    CHECK_INT(value, 123);
    CHECK(str_to_int("-45", &value));
    CHECK_INT(value, -45);
    CHECK(str_to_int("+7", &value));
    CHECK_INT(value, 7);
    CHECK(str_to_int("007", &value));
    CHECK_INT(value, 7);
    CHECK(str_to_int("2147483647", &value));
    CHECK_INT(value, INT_MAX);
    CHECK(str_to_int("-2147483648", &value));
    CHECK_INT(value, INT_MIN);
    value = 99;
    CHECK(!str_to_int("", &value));
    CHECK(!str_to_int("-", &value));
    CHECK(!str_to_int("12a", &value));
    CHECK(!str_to_int(" 3", &value));
    CHECK(!str_to_int("2147483648", &value));
    CHECK(!str_to_int("-2147483649", &value));
    CHECK(!str_to_int("99999999999999999999999", &value));
    CHECK_INT(value, 99);
}

static void ej9(void) {
    int h = -1, m = -1;
    CHECK(parse_time("09:05", &h, &m));
    CHECK_INT(h, 9);
    CHECK_INT(m, 5);
    CHECK(parse_time("23:59", &h, &m));
    CHECK_INT(h, 23);
    CHECK_INT(m, 59);
    CHECK(parse_time("00:00", &h, &m));
    CHECK_INT(h + m, 0);
    h = m = 42;
    CHECK(!parse_time("24:00", &h, &m));
    CHECK(!parse_time("12:60", &h, &m));
    CHECK(!parse_time("9:05", &h, &m));
    CHECK(!parse_time("12:345", &h, &m));
    CHECK(!parse_time("ab:cd", &h, &m));
    CHECK(!parse_time("12-30", &h, &m));
    CHECK(!parse_time("", &h, &m));
    CHECK_INT(h, 42);
    CHECK_INT(m, 42);
}

TK_MAIN({"ej1 swap", ej1},
        {"ej2 increment_by, min_max", ej2},
        {"ej3 divide", ej3},
        {"ej4 sort3", ej4},
        {"ej5 find_first, max_element", ej5},
        {"ej6 swap_pointers, point_to_larger", ej6},
        {"ej7 add_minutes", ej7},
        {"ej8 str_to_int", ej8},
        {"ej9 parse_time", ej9})
