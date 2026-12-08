/* # 04 · Punteros: trazas de valores
 *
 * Ejercicios del estilo del ejercicio 3 del final: leés el código, seguís el
 * valor de cada variable línea por línea y escribís qué imprime. No hay
 * TODO ni tests: la respuesta la tenés que deducir vos.
 *
 * Cómo trabajar cada traza:
 *   1. Sin correr nada, armá una tabla con una columna por variable y una
 *      fila por línea (el formato está en la traza 1). Los punteros se
 *      anotan según a dónde apuntan (p = &a), no con un número: la
 *      dirección real cambia en cada ejecución.
 *   2. Escribí la salida que predecís en "Tu salida:".
 *   3. Respondé la pregunta de la traza.
 *   4. Recién entonces corré SÓLO esa traza para comprobar la salida
 *      (necesitás Docker Desktop abierto):
 *
 *        cd C:\Projects\leng-prog\c
 *        docker run --rm -v "${PWD}:/work" -w /work gcc:14 sh -c "gcc -std=c11 -Wall -Wextra -o build/value-pointers 04-pointers/value-pointers.c && ./build/value-pointers 3"
 *
 *      Cambiá el 3 por el número de traza. "todas" corre las 13 (y te
 *      muestra las respuestas de todas, así que mejor de a una).
 *   5. El programa sólo muestra la salida final. La tabla completa y la
 *      respuesta a cada pregunta están en solutions/value-pointers.md.
 *
 * Truco para leer cada línea: contá los * del lado izquierdo del =. Cada *
 * sigue UNA flecha. La caja a la que llegás es la única que cambia.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ── Traza 1 ★ ─────────────────────────────────────────────────────────────
 * & y *.
 * Indicá a, b, p y *p después de cada línea, y escribí la salida.
 *
 *   Tabla (la primera fila es un ejemplo; completá el resto):
 *     línea                 a     b     p     *p
 *     int a = 3, b = 7;     3     7     -     -
 *     int *p = &a;          .     .     .     .
 *     *p = *p + b;          .     .     .     .
 *     p = &b;               .     .     .     .
 *     *p -= a;              .     .     .     .
 *
 * Pregunta: la línea `p = &b`, ¿modifica algún int? ¿Por qué cambia *p?
 *
 * Tu salida:
 */
static void traza1(void) {
    int a = 3, b = 7;
    int *p = &a;
    *p = *p + b;
    p = &b;
    *p -= a;
    printf("%d %d %d\n", a, b, *p);
}

/* ── Traza 2 ★ ─────────────────────────────────────────────────────────────
 * Ojo con la declaración.
 * Indicá a, q, p y *p después de cada línea, y escribí la salida.
 *
 * Pregunta: ¿qué tipo tiene q? ¿Qué pasaría si agregaras la línea `q = &a;`?
 *
 * Tu salida:
 */
static void traza2(void) {
    int a = 2;
    int *p, q;
    p = &a;
    q = *p + 1;
    *p = q * q;
    q = q + *p;
    printf("%d %d %d\n", a, q, *p);
}

/* ── Traza 3 ★ ─────────────────────────────────────────────────────────────
 * Dos punteros a la misma variable.
 * Indicá x, y, p y q después de cada línea, y escribí la salida.
 *
 * Pregunta: `int *q = p;`, ¿copia el 5 o copia otra cosa? Después de
 * `q = &y`, ¿cambió p?
 *
 * Tu salida:
 */
static void traza3(void) {
    int x = 5, y = 1;
    int *p = &x;
    int *q = p;
    *q = 8;
    q = &y;
    *p = *q + *p;
    *q = *p * 2;
    printf("%d %d %d %d\n", x, y, *p, *q);
}

/* ── Traza 4 ★ ─────────────────────────────────────────────────────────────
 * `*p = *q` contra `p = q`.
 * Indicá a, b, c, p y q después de cada línea, y escribí la salida.
 *
 * Pregunta: ¿qué diferencia hay entre `*p = *q` y `p = q`? ¿Después de cuál
 * de las dos, modificar *p también modifica *q?
 *
 * Tu salida:
 */
static void traza4(void) {
    int a = 1, b = 2, c = 3;
    int *p = &a, *q = &b;
    *p = *q;
    p = q;
    *p = c;
    q = &c;
    *q = *p + a;
    printf("%d %d %d %d %d\n", a, b, c, *p, *q);
}

/* ── Traza 5 ★★ ────────────────────────────────────────────────────────────
 * Comparar punteros contra comparar valores. En C, una comparación vale
 * 1 (verdadero) o 0 (falso).
 * Indicá a, b, p y q después de cada línea, y escribí la salida (son dos
 * líneas).
 *
 * Pregunta: ¿qué compara `p == q` y qué compara `*p == *q`? ¿Puede valer
 * 1 `p == q` y 0 `*p == *q`? ¿Y al revés?
 *
 * Tu salida:
 */
static void traza5(void) {
    int a = 5, b = 5;
    int *p = &a, *q = &b;
    printf("%d %d\n", p == q, *p == *q);
    q = p;
    *q = 6;
    printf("%d %d %d\n", p == q, *p == *q, a == b);
}

/* ── Traza 6 ★★ ────────────────────────────────────────────────────────────
 * Puntero a puntero, como en el final.
 * Indicá a, b, p, *p y **q después de cada línea, y escribí la salida.
 *
 * Pregunta: ¿qué variable modifica `*q = ...` y cuál `**q = ...`? ¿Por qué
 * *p y **q valen siempre lo mismo en esta traza? ¿Cambia q alguna vez?
 *
 * Tu salida:
 */
static void traza6(void) {
    int a = 4, b = 9;
    int *p = &a;
    int **q = &p;
    **q *= 3;
    *q = &b;
    (*p)--;
    **q += a;
    printf("%d %d %d %d\n", a, b, *p, **q);
}

/* ── Traza 7 ★★ ────────────────────────────────────────────────────────────
 * `*p++` contra `(*p)++` (un anticipo del tema 09).
 * Indicá v[0], v[1], v[2] y a qué elemento apunta p después de cada línea,
 * y escribí la salida.
 *
 * Pregunta: ¿qué hace `*p++ = 5`? ¿Qué pasaría si después hicieras otro
 * `p++` y leyeras *p?
 *
 * Tu salida:
 */
static void traza7(void) {
    int v[3] = {10, 20, 30};
    int *p = v;
    (*p)++;
    p++;
    *p++ = 5;
    *p += v[0];
    printf("%d %d %d %d\n", v[0], v[1], v[2], *p);
}

/* ── Traza 8 ★★ ────────────────────────────────────────────────────────────
 * Parámetro por valor contra parámetro por puntero.
 * Indicá a y b después de cada llamada (y x, y dentro de la función), y
 * escribí la salida.
 *
 * Pregunta: ¿por qué `x = x + 1` no cambia la variable de quien llama, y
 * `*y = ...` sí?
 *
 * Tu salida:
 */
static void acumular(int x, int *y) {
    x = x + 1;
    *y = *y + x;
}

static void traza8(void) {
    int a = 2, b = 3;
    acumular(a, &b);
    acumular(b, &a);
    printf("%d %d\n", a, b);
}

/* ── Traza 9 ★★ ────────────────────────────────────────────────────────────
 * La función cambia a dónde apunta su parámetro.
 * Indicá a, b y pa en traza9, y p, q dentro de redirigir, y escribí la
 * salida.
 *
 * Pregunta: dentro de redirigir, `p = q`, ¿cambia pa? ¿Qué firma necesitaría
 * la función para poder cambiar a dónde apunta pa?
 *
 * Tu salida:
 */
static void redirigir(int *p, int *q) {
    *p = 100;
    p = q;
    *p = 200;
}

static void traza9(void) {
    int a = 1, b = 2;
    int *pa = &a;
    redirigir(pa, &b);
    *pa += 1;
    printf("%d %d %d\n", a, b, *pa);
}

/* ── Traza 10 ★★ ───────────────────────────────────────────────────────────
 * Puntero a puntero como parámetro.
 * Indicá a, b y p en traza10, y pp, r dentro de mover, y escribí la salida.
 *
 * Pregunta: comparala con la traza 9. ¿Por qué acá el p de quien llama sí
 * cambia?
 *
 * Tu salida:
 */
static void mover(int **pp, int *r) {
    **pp += 1;
    *pp = r;
    **pp *= 2;
}

static void traza10(void) {
    int a = 5, b = 10;
    int *p = &a;
    mover(&p, &b);
    *p -= a;
    printf("%d %d %d\n", a, b, *p);
}

/* ── Traza 11 ★★★ ──────────────────────────────────────────────────────────
 * Dos parámetros que apuntan a la misma variable.
 * Indicá a, b, *x y *y después de cada línea de cada llamada, y escribí la
 * salida.
 *
 * Pregunta: en la segunda llamada, ¿por qué el resultado no es
 * 6 * 2 + 6 = 18? ¿Rust permitiría una llamada así?
 *
 * Tu salida:
 */
static void duplicar_y_sumar(int *x, int *y) {
    *x = *x * 2;
    *y = *y + *x;
}

static void traza11(void) {
    int a = 3, b = 4;
    duplicar_y_sumar(&a, &b);
    duplicar_y_sumar(&a, &a);
    printf("%d %d\n", a, b);
}

/* ── Traza 12 ★★★ ──────────────────────────────────────────────────────────
 * Una función que devuelve un puntero.
 * Indicá a, b y m después de cada línea, y escribí la salida.
 *
 * Pregunta: ¿es seguro usar el puntero que devuelve mayor? ¿Por qué sí acá
 * y no en make_counter (pregunta 5 del README)? ¿Por qué compila la línea
 * `*mayor(&a, &b) -= 20;`?
 *
 * Tu salida:
 */
static int *mayor(int *x, int *y) {
    return (*x >= *y) ? x : y;
}

static void traza12(void) {
    int a = 4, b = 9;
    int *m = mayor(&a, &b);
    *m = 0;
    m = mayor(&a, &b);
    *m += 10;
    *mayor(&a, &b) -= 20;
    printf("%d %d %d\n", a, b, *m);
}

/* ── Traza 13 ★★★ ──────────────────────────────────────────────────────────
 * Tres niveles.
 * Indicá a, b, p, q, pp y ppp después de cada línea, y escribí la salida.
 *
 * Pregunta: dibujá las cajas y flechas al final de la traza. ¿Qué variable
 * modifica `*ppp = &q`?
 *
 * Tu salida:
 */
static void traza13(void) {
    int a = 1, b = 2;
    int *p = &a, *q = &b;
    int **pp = &p;
    int ***ppp = &pp;
    ***ppp = 7;
    **ppp = q;
    ***ppp += a;
    *ppp = &q;
    *pp = &a;
    **pp -= 4;
    printf("%d %d %d %d %d\n", a, b, *p, *q, ***ppp);
}

/* ── De acá para abajo no hay ejercicios: sólo elige qué traza correr. ──── */

#define CANTIDAD 13

static void correr(int n) {
    printf("== Traza %d ==\n", n);
    switch (n) {
    case 1:  traza1();  break;
    case 2:  traza2();  break;
    case 3:  traza3();  break;
    case 4:  traza4();  break;
    case 5:  traza5();  break;
    case 6:  traza6();  break;
    case 7:  traza7();  break;
    case 8:  traza8();  break;
    case 9:  traza9();  break;
    case 10: traza10(); break;
    case 11: traza11(); break;
    case 12: traza12(); break;
    case 13: traza13(); break;
    default: printf("No existe: hay trazas de 1 a %d.\n", CANTIDAD);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Uso: value-pointers <n> [<n> ...]   (n de 1 a %d)\n", CANTIDAD);
        printf("     value-pointers todas\n");
        printf("Predeci la salida en papel antes de correr cada traza.\n");
        return 1;
    }
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "todas") == 0) {
            for (int n = 1; n <= CANTIDAD; n++) correr(n);
        } else {
            correr(atoi(argv[i]));
        }
    }
    return 0;
}
