/* # 05 · Structs, typedef, enum y union
 *
 * Agrupar datos con struct, acceder con . y ->, y decidir entre pasar una
 * copia o un puntero (clases C-01 y C-02, Guía 1). Los tipos están en
 * exercises.h: leelos antes de empezar.
 *
 *     .\test.ps1 05-structs
 *     .\test.ps1 05-structs ej7
 */
#include <math.h>
#include <string.h>
#include "exercises.h"
#include "todo.h"

/* ── Ejercicio 1 ★ ─────────────────────────────────────────────────────────
 * Sumá dos puntos coordenada a coordenada, y calculá la distancia entre dos
 * puntos (sqrt está en <math.h>). Los structs se reciben y se devuelven por
 * valor: son copias. */
Point point_add(Point a, Point b) {
    TODO();
}

double point_distance(Point a, Point b) {
    TODO();
}

/* ── Ejercicio 2 ★ ─────────────────────────────────────────────────────────
 * Ahora sí hay que modificar el punto de quien llama, así que se recibe un
 * puntero. p->x es lo mismo que (*p).x.
 * point_scale multiplica las dos coordenadas por `factor`; point_translate
 * les suma dx y dy. */
void point_scale(Point *p, double factor) {
    TODO();
}

void point_translate(Point *p, double dx, double dy) {
    TODO();
}

/* ── Ejercicio 3 ★ ─────────────────────────────────────────────────────────
 * Armá una Person. El nombre se COPIA al arreglo `name`: si es más largo que
 * NAME_SIZE - 1 caracteres, se corta, y siempre termina en '\0'.
 * ¿Por qué no alcanza con `p.name = name`? ¿Qué problema tiene
 * strncpy(p.name, name, NAME_SIZE) con un nombre largo? */
Person make_person(const char *name, int age, float height) {
    TODO();
}

/* ── Ejercicio 4 ★★ ────────────────────────────────────────────────────────
 * La persona más alta (Guía 1). Devolvé un puntero a ella dentro del arreglo
 * (la primera, si hay empate), o NULL si n == 0. ¿Por qué const Person *? */
const Person *tallest(const Person people[], int n) {
    TODO();
}

/* Escribí los datos con el formato de la Guía 1. La altura, sin decimales:
 *
 *     Name: Shaquille O'Neal
 *     Age: 53
 *     Height: 216cm */
void print_person(FILE *out, const Person *p) {
    TODO();
}

/* ── Ejercicio 5 ★★ ────────────────────────────────────────────────────────
 * Ordená por edad, de menor a mayor, con inserción. Si dos personas tienen la
 * misma edad, conservan el orden en que estaban (orden estable).
 * Un struct se copia entero con `=`, incluido el arreglo `name`. */
void sort_by_age(Person people[], int n) {
    TODO();
}

/* ── Ejercicio 6 ★★ ────────────────────────────────────────────────────────
 * Área de un rectángulo, y si contiene a un punto (los bordes cuentan). */
double rect_area(Rect r) {
    TODO();
}

bool rect_contains(Rect r, Point p) {
    TODO();
}

/* El menor rectángulo que contiene todos los puntos. n >= 1. */
Rect bounding_box(const Point points[], int n) {
    TODO();
}

/* ── Ejercicio 7 ★★ ────────────────────────────────────────────────────────
 * Pasar un struct por valor copia TODO, también el arreglo que tiene adentro.
 * - smallvec_append recibe una copia: devolvé esa copia con `x` agregado al
 *   final. El SmallVec de quien llama no cambia. Si está lleno
 *   (SMALLVEC_CAPACITY elementos), devolvela sin cambios.
 * - smallvec_push recibe un puntero: agregá `x` al SmallVec de quien llama.
 *   Devolvé false si está lleno.
 * ¿Cuántos bytes se copian en cada llamada a smallvec_append? */
SmallVec smallvec_append(SmallVec v, int x) {
    TODO();
}

bool smallvec_push(SmallVec *v, int x) {
    TODO();
}

/* ── Ejercicio 8 ★★★ ───────────────────────────────────────────────────────
 * Fracciones normalizadas: den > 0 y sin factores comunes.
 * fraction_make(2, -4) == {-1, 2}, fraction_make(0, 5) == {0, 1}.
 * Si den == 0, devolvé {0, 0} (inválida). Necesitás un mcd. */
Fraction fraction_make(int num, int den) {
    TODO();
}

/* La suma, normalizada. Si alguna es inválida, el resultado es {0, 0}. */
Fraction fraction_add(Fraction a, Fraction b) {
    TODO();
}

/* -1 si a < b, 0 si son iguales y 1 si a > b. Las dos son válidas y están
 * normalizadas. ¿Por qué comparar a.num * b.den con b.num * a.den sólo es
 * correcto si los denominadores son positivos? (Es la errata de la clase
 * Haskell-04.) Hacé las multiplicaciones en long long. */
int fraction_compare(Fraction a, Fraction b) {
    TODO();
}

/* ── Ejercicio 9 ★★★ ───────────────────────────────────────────────────────
 * Unión etiquetada (es lo que en Rust es un enum con datos, y en Haskell un
 * tipo algebraico). Según s->kind, leé el campo correspondiente de s->as.
 * - Círculo: π·r² y 2·π·r (usá SHAPE_PI).
 * - Rectángulo: ancho·alto y 2·(ancho + alto).
 * - Triángulo con lados a, b, c: perímetro a + b + c; área con la fórmula de
 *   Herón, √(s(s−a)(s−b)(s−c)) con s el semiperímetro.
 * Si los lados no forman un triángulo (algún lado >= la suma de los otros
 * dos), el área y el perímetro valen -1.
 * ¿Qué pasa si leés s->as.circle.radius de un rectángulo? */
double shape_area(const Shape *s) {
    TODO();
}

double shape_perimeter(const Shape *s) {
    TODO();
}
