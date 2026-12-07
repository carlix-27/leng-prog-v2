#include "testkit.h"
#include "exercises.h"

static void ej1(void) {
    Point a = {1, 2}, b = {3, -5};
    Point sum = point_add(a, b);
    CHECK_DBL(sum.x, 4);
    CHECK_DBL(sum.y, -3);
    CHECK_DBL(a.x, 1);
    CHECK_DBL(point_distance((Point){0, 0}, (Point){3, 4}), 5);
    CHECK_DBL(point_distance(a, a), 0);
    CHECK_DBL(point_distance((Point){-1, -1}, (Point){1, 1}), 2.8284271247461903);
}

static void ej2(void) {
    Point p = {2, -3};
    point_scale(&p, 2);
    CHECK_DBL(p.x, 4);
    CHECK_DBL(p.y, -6);
    point_translate(&p, -4, 10);
    CHECK_DBL(p.x, 0);
    CHECK_DBL(p.y, 4);
    Point points[2] = {{1, 1}, {5, 5}};
    point_scale(&points[1], 0.5);
    CHECK_DBL(points[1].x, 2.5);
    CHECK_DBL(points[0].x, 1);
}

static void ej3(void) {
    Person p = make_person("Shaquille O'Neal", 53, 216);
    CHECK_STR(p.name, "Shaquille O'Neal");
    CHECK_INT(p.age, 53);
    CHECK_DBL(p.height, 216);
    const char *long_name = "Pablo Diego Jose Francisco de Paula Juan Nepomuceno Maria";
    Person q = make_person(long_name, 91, 162);
    CHECK_INT(strlen(q.name), NAME_SIZE - 1);
    CHECK(strncmp(q.name, long_name, NAME_SIZE - 1) == 0);
    Person e = make_person("", 1, 50);
    CHECK_STR(e.name, "");
}

static void ej4(void) {
    Person people[] = {
        {"Ana", 30, 165},
        {"Shaquille O'Neal", 53, 216},
        {"Beto", 25, 180},
        {"Manute Bol", 47, 216},
    };
    CHECK_PTR(tallest(people, 4), &people[1]);
    CHECK_PTR(tallest(people, 1), &people[0]);
    CHECK_PTR(tallest(people + 2, 2), &people[3]);
    CHECK_NULL(tallest(people, 0));

    FILE *out = tk_output();
    print_person(out, &people[1]);
    CHECK_STR(tk_text(out), "Name: Shaquille O'Neal\nAge: 53\nHeight: 216cm\n");
    out = tk_output();
    print_person(out, &people[2]);
    CHECK_STR(tk_text(out), "Name: Beto\nAge: 25\nHeight: 180cm\n");
}

static void ej5(void) {
    Person people[] = {
        {"Ana", 30, 165}, {"Beto", 25, 180}, {"Caro", 30, 170},
        {"Dani", 18, 175}, {"Eli", 25, 160},
    };
    sort_by_age(people, 5);
    const char *expected[] = {"Dani", "Beto", "Eli", "Ana", "Caro"};
    int ages[] = {18, 25, 25, 30, 30};
    for (int i = 0; i < 5; i++) {
        CHECK_STR(people[i].name, expected[i]);
        CHECK_INT(people[i].age, ages[i]);
    }
    CHECK_DBL(people[0].height, 175);
    sort_by_age(people, 0);
    CHECK_STR(people[0].name, "Dani");
}

static void ej6(void) {
    Rect r = {{0, 0}, {4, 3}};
    CHECK_DBL(rect_area(r), 12);
    CHECK(rect_contains(r, (Point){1, 1}));
    CHECK(rect_contains(r, (Point){4, 3}));
    CHECK(rect_contains(r, (Point){0, 2}));
    CHECK(!rect_contains(r, (Point){4.5, 1}));
    CHECK(!rect_contains(r, (Point){1, -0.1}));

    Point points[] = {{1, 5}, {-2, 3}, {4, -1}, {0, 0}};
    Rect box = bounding_box(points, 4);
    CHECK_DBL(box.min.x, -2);
    CHECK_DBL(box.min.y, -1);
    CHECK_DBL(box.max.x, 4);
    CHECK_DBL(box.max.y, 5);
    Rect single = bounding_box(points, 1);
    CHECK_DBL(rect_area(single), 0);
    CHECK_DBL(single.max.y, 5);
}

static void ej7(void) {
    SmallVec a = {.len = 0};
    SmallVec b = smallvec_append(a, 5);
    CHECK_INT(a.len, 0);
    CHECK_INT(b.len, 1);
    CHECK_INT(b.items[0], 5);
    SmallVec c = smallvec_append(b, 6);
    CHECK_INT(b.len, 1);
    CHECK_INTS(c.items, c.len, 5, 6);

    SmallVec v = {.len = 0};
    for (int i = 1; i <= SMALLVEC_CAPACITY; i++) CHECK(smallvec_push(&v, i * 10));
    CHECK_INT(v.len, SMALLVEC_CAPACITY);
    CHECK(!smallvec_push(&v, 99));
    CHECK_INTS(v.items, v.len, 10, 20, 30, 40, 50, 60, 70, 80);
    SmallVec full = smallvec_append(v, 99);
    CHECK_INT(full.len, SMALLVEC_CAPACITY);
    CHECK_INT(full.items[SMALLVEC_CAPACITY - 1], 80);
}

static void check_fraction(Fraction f, int num, int den, int line) {
    tk_check_int(f.num, num, "num", line);
    tk_check_int(f.den, den, "den", line);
}
#define CHECK_FRACTION(f, num, den) check_fraction((f), (num), (den), __LINE__)

static void ej8(void) {
    CHECK_FRACTION(fraction_make(2, -4), -1, 2);
    CHECK_FRACTION(fraction_make(6, 4), 3, 2);
    CHECK_FRACTION(fraction_make(-6, -4), 3, 2);
    CHECK_FRACTION(fraction_make(0, 5), 0, 1);
    CHECK_FRACTION(fraction_make(7, 1), 7, 1);
    CHECK_FRACTION(fraction_make(3, 0), 0, 0);

    Fraction half = fraction_make(1, 2), third = fraction_make(1, 3);
    CHECK_FRACTION(fraction_add(half, third), 5, 6);
    CHECK_FRACTION(fraction_add(half, half), 1, 1);
    CHECK_FRACTION(fraction_add(half, fraction_make(-1, 2)), 0, 1);
    CHECK_FRACTION(fraction_add(half, fraction_make(1, 0)), 0, 0);
    /* 65536 · 65536 no entra en un int: hay que multiplicar en long long. */
    CHECK_FRACTION(fraction_add(fraction_make(1, 65536), fraction_make(1, 65536)), 1, 32768);

    CHECK_INT(fraction_compare(half, third), 1);
    CHECK_INT(fraction_compare(third, half), -1);
    CHECK_INT(fraction_compare(half, fraction_make(2, 4)), 0);
    CHECK_INT(fraction_compare(fraction_make(-1, 2), third), -1);
    CHECK_INT(fraction_compare(fraction_make(1, -2), fraction_make(-1, 3)), -1);
    CHECK_INT(fraction_compare(fraction_make(100000, 3), fraction_make(99999, 3)), 1);
    CHECK_INT(fraction_compare(fraction_make(2147483647, 3), fraction_make(2147483646, 5)), 1);
}

static void ej9(void) {
    Shape circle = {.kind = SHAPE_CIRCLE, .as.circle = {2}};
    Shape rectangle = {.kind = SHAPE_RECTANGLE, .as.rectangle = {3, 4}};
    Shape triangle = {.kind = SHAPE_TRIANGLE, .as.triangle = {3, 4, 5}};
    Shape broken = {.kind = SHAPE_TRIANGLE, .as.triangle = {1, 2, 10}};
    Shape flat = {.kind = SHAPE_TRIANGLE, .as.triangle = {1, 2, 3}};
    CHECK_DBL(shape_area(&circle), 4 * SHAPE_PI);
    CHECK_DBL(shape_perimeter(&circle), 4 * SHAPE_PI);
    CHECK_DBL(shape_area(&rectangle), 12);
    CHECK_DBL(shape_perimeter(&rectangle), 14);
    CHECK_DBL(shape_area(&triangle), 6);
    CHECK_DBL(shape_perimeter(&triangle), 12);
    CHECK_DBL(shape_area(&broken), -1);
    CHECK_DBL(shape_perimeter(&broken), -1);
    CHECK_DBL(shape_area(&flat), -1);
}

TK_MAIN({"ej1 point_add, point_distance", ej1},
        {"ej2 point_scale, point_translate", ej2},
        {"ej3 make_person", ej3},
        {"ej4 tallest, print_person", ej4},
        {"ej5 sort_by_age", ej5},
        {"ej6 rect_area, rect_contains, bounding_box", ej6},
        {"ej7 smallvec_append, smallvec_push", ej7},
        {"ej8 fraction_make, fraction_add, fraction_compare", ej8},
        {"ej9 shape_area, shape_perimeter", ej9})
