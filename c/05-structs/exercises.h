/* Tema 05 · Structs, typedef, enum y union. Las consignas están en exercises.c. */
#ifndef EXERCISES_H
#define EXERCISES_H

#include <stdbool.h>
#include <stdio.h>

typedef struct {
    double x;
    double y;
} Point;

/* Un rectángulo con lados paralelos a los ejes: `min` es la esquina inferior
 * izquierda y `max` la superior derecha. */
typedef struct {
    Point min;
    Point max;
} Rect;

/* La de la clase y la Guía 1. */
#define NAME_SIZE 50
typedef struct {
    char name[NAME_SIZE];
    int age;
    float height;
} Person;

#define SMALLVEC_CAPACITY 8
typedef struct {
    int items[SMALLVEC_CAPACITY];
    int len;
} SmallVec;

/* Normalizada: den > 0 y num/den irreducible. {0, 0} marca una fracción
 * inválida (denominador cero). */
typedef struct {
    int num;
    int den;
} Fraction;

#define SHAPE_PI 3.14159265358979323846

typedef enum { SHAPE_CIRCLE, SHAPE_RECTANGLE, SHAPE_TRIANGLE } ShapeKind;

/* Unión etiquetada: `kind` dice cuál de los campos de `as` es válido. */
typedef struct {
    ShapeKind kind;
    union {
        struct {
            double radius;
        } circle;
        struct {
            double width;
            double height;
        } rectangle;
        struct {
            double a;
            double b;
            double c;
        } triangle;
    } as;
} Shape;

/* Ejercicio 1 */
Point point_add(Point a, Point b);
double point_distance(Point a, Point b);

/* Ejercicio 2 */
void point_scale(Point *p, double factor);
void point_translate(Point *p, double dx, double dy);

/* Ejercicio 3 */
Person make_person(const char *name, int age, float height);

/* Ejercicio 4 */
const Person *tallest(const Person people[], int n);
void print_person(FILE *out, const Person *p);

/* Ejercicio 5 */
void sort_by_age(Person people[], int n);

/* Ejercicio 6 */
double rect_area(Rect r);
bool rect_contains(Rect r, Point p);
Rect bounding_box(const Point points[], int n);

/* Ejercicio 7 */
SmallVec smallvec_append(SmallVec v, int x);
bool smallvec_push(SmallVec *v, int x);

/* Ejercicio 8 */
Fraction fraction_make(int num, int den);
Fraction fraction_add(Fraction a, Fraction b);
int fraction_compare(Fraction a, Fraction b);

/* Ejercicio 9 */
double shape_area(const Shape *s);
double shape_perimeter(const Shape *s);

#endif
