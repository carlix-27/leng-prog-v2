/* Solución de referencia del tema 05 · Structs, typedef, enum y union. */
#include <math.h>
#include <string.h>
#include "../exercises.h"

/* ── Ejercicio 1 ── */

Point point_add(Point a, Point b) {
    return (Point){a.x + b.x, a.y + b.y};
}

double point_distance(Point a, Point b) {
    double dx = a.x - b.x, dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}

/* ── Ejercicio 2 ── */

void point_scale(Point *p, double factor) {
    p->x *= factor;
    p->y *= factor;
}

void point_translate(Point *p, double dx, double dy) {
    p->x += dx;
    p->y += dy;
}

/* ── Ejercicio 3 ── */

/* Un arreglo no se puede asignar: `p.name = name` no compila. strncpy con un
 * nombre largo copia NAME_SIZE caracteres y NO escribe el '\0'. snprintf
 * corta y siempre termina la cadena. */
Person make_person(const char *name, int age, float height) {
    Person p;
    snprintf(p.name, sizeof p.name, "%s", name);
    p.age = age;
    p.height = height;
    return p;
}

/* ── Ejercicio 4 ── */

/* const Person *: la función devuelve un puntero dentro de un arreglo que
 * recibió como const, y no debe permitir que se modifique a través de él. */
const Person *tallest(const Person people[], int n) {
    if (n == 0) return NULL;
    const Person *best = &people[0];
    for (int i = 1; i < n; i++)
        if (people[i].height > best->height) best = &people[i];
    return best;
}

void print_person(FILE *out, const Person *p) {
    fprintf(out, "Name: %s\nAge: %d\nHeight: %.0fcm\n", p->name, p->age, p->height);
}

/* ── Ejercicio 5 ── */

/* Con `>` (y no `>=`) los iguales no se saltean: el orden es estable. */
void sort_by_age(Person people[], int n) {
    for (int i = 1; i < n; i++) {
        Person current = people[i];
        int j = i - 1;
        while (j >= 0 && people[j].age > current.age) {
            people[j + 1] = people[j];
            j--;
        }
        people[j + 1] = current;
    }
}

/* ── Ejercicio 6 ── */

double rect_area(Rect r) {
    return (r.max.x - r.min.x) * (r.max.y - r.min.y);
}

bool rect_contains(Rect r, Point p) {
    return p.x >= r.min.x && p.x <= r.max.x && p.y >= r.min.y && p.y <= r.max.y;
}

Rect bounding_box(const Point points[], int n) {
    Rect box = {points[0], points[0]};
    for (int i = 1; i < n; i++) {
        if (points[i].x < box.min.x) box.min.x = points[i].x;
        if (points[i].y < box.min.y) box.min.y = points[i].y;
        if (points[i].x > box.max.x) box.max.x = points[i].x;
        if (points[i].y > box.max.y) box.max.y = points[i].y;
    }
    return box;
}

/* ── Ejercicio 7 ── */

/* `v` es una copia local: modificarla no afecta a quien llama. Cada llamada
 * copia sizeof(SmallVec) bytes (8 int + 1 int = 36) al entrar y al salir. */
SmallVec smallvec_append(SmallVec v, int x) {
    if (v.len < SMALLVEC_CAPACITY) v.items[v.len++] = x;
    return v;
}

bool smallvec_push(SmallVec *v, int x) {
    if (v->len >= SMALLVEC_CAPACITY) return false;
    v->items[v->len++] = x;
    return true;
}

/* ── Ejercicio 8 ── */

static long long gcd(long long a, long long b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) {
        long long rest = a % b;
        a = b;
        b = rest;
    }
    return a;
}

static Fraction normalize(long long num, long long den) {
    if (den == 0) return (Fraction){0, 0};
    if (den < 0) {
        num = -num;
        den = -den;
    }
    long long divisor = gcd(num, den); /* nunca 0: den > 0 */
    return (Fraction){(int)(num / divisor), (int)(den / divisor)};
}

Fraction fraction_make(int num, int den) {
    return normalize(num, den);
}

Fraction fraction_add(Fraction a, Fraction b) {
    if (a.den == 0 || b.den == 0) return (Fraction){0, 0};
    return normalize((long long)a.num * b.den + (long long)b.num * a.den,
                     (long long)a.den * b.den);
}

/* a/b < c/d  ⟺  a·d < c·b  sólo si b·d > 0: multiplicar una desigualdad por
 * un número negativo la invierte. Como están normalizadas, los dos
 * denominadores son positivos. */
int fraction_compare(Fraction a, Fraction b) {
    long long left = (long long)a.num * b.den;
    long long right = (long long)b.num * a.den;
    return (left > right) - (left < right);
}

/* ── Ejercicio 9 ── */

static bool valid_triangle(double a, double b, double c) {
    return a > 0 && b > 0 && c > 0 && a < b + c && b < a + c && c < a + b;
}

/* Leer un campo de la unión que no corresponde al `kind` da los bytes de
 * otro campo interpretados como si fueran éste: un valor sin sentido. */
double shape_area(const Shape *s) {
    switch (s->kind) {
    case SHAPE_CIRCLE:
        return SHAPE_PI * s->as.circle.radius * s->as.circle.radius;
    case SHAPE_RECTANGLE:
        return s->as.rectangle.width * s->as.rectangle.height;
    case SHAPE_TRIANGLE: {
        double a = s->as.triangle.a, b = s->as.triangle.b, c = s->as.triangle.c;
        if (!valid_triangle(a, b, c)) return -1;
        double half = (a + b + c) / 2;
        return sqrt(half * (half - a) * (half - b) * (half - c));
    }
    }
    return -1;
}

double shape_perimeter(const Shape *s) {
    switch (s->kind) {
    case SHAPE_CIRCLE:
        return 2 * SHAPE_PI * s->as.circle.radius;
    case SHAPE_RECTANGLE:
        return 2 * (s->as.rectangle.width + s->as.rectangle.height);
    case SHAPE_TRIANGLE: {
        double a = s->as.triangle.a, b = s->as.triangle.b, c = s->as.triangle.c;
        return valid_triangle(a, b, c) ? a + b + c : -1;
    }
    }
    return -1;
}
