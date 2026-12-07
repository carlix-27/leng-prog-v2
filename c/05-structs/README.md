# 05 · Structs, `typedef`, `enum` y `union`

> Clases [C-01](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/C-01.md) y [C-02](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/C-02.md) (*Structures in C*) · [Guía 1](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/guide-1.md) (persona más alta) · [ejemplo `item_t`](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/c-examples/memory/main.c)

Un `struct` agrupa datos con nombre, como los campos de una clase de Java pero sin métodos. Lo importante de este tema es qué se **copia** y qué se **comparte**: un struct se copia entero al asignarlo o al pasarlo a una función.

## Qué tenés que dominar

- Declarar, inicializar y acceder (`.` y `->`).
- `typedef` para no escribir `struct` cada vez.
- Pasar un struct por valor (copia) o por puntero (se comparte), y cuándo conviene cada uno.
- Arreglos de structs y structs que contienen arreglos.
- `enum` para nombrar casos y `union` etiquetada para datos que dependen del caso.

## Teoría

### 1. Declarar e inicializar

```c
struct Person {
    char name[50];
    int age;
    float height;
};

struct Person a = {"Jack", 18, 180};                    /* en orden */
struct Person b = {.age = 21, .name = "John"};          /* por nombre: lo que falta vale 0 */
struct Person c;                                         /* local sin inicializar: basura */
strcpy(c.name, "John Doe");                              /* un arreglo no se asigna con = */
c.age = 30;
```

Con `typedef` el tipo se usa sin la palabra `struct`:

```c
typedef struct {
    double x;
    double y;
} Point;

Point p = {1.0, 2.0};
```

`typedef struct Node { ... } Node;` le da nombre a la etiqueta (`struct Node`) y al tipo (`Node`). La etiqueta hace falta cuando el struct se apunta a sí mismo ([tema 07](../07-linked-structures/README.md)).

### 2. `.` y `->`

```c
Point p = {1, 2};
Point *q = &p;
p.x = 10;          /* acceso directo */
(*q).x = 10;       /* a través del puntero: los paréntesis son necesarios */
q->x = 10;         /* lo mismo, más corto */
```

### 3. Asignar es copiar

```c
Person a = {"Ana", 30, 165};
Person b = a;          /* copia TODOS los bytes, incluido el arreglo name */
b.name[0] = 'E';       /* a.name sigue siendo "Ana" */
```

- Asignar un struct copia todo su contenido, incluidos los arreglos que tiene adentro. Por eso `name` como arreglo hace que cada `Person` sea dueña de su nombre.
- Si en cambio el campo fuera `char *name`, se copiaría **la dirección**: `a` y `b` compartirían el mismo texto. Es la diferencia entre copia profunda y copia superficial que en Rust separa `Clone` de mover.
- Los structs no se comparan con `==`. Hay que comparar campo por campo.

### 4. Por valor o por puntero

```c
double area(Rect r);                  /* copia: no puede modificar el original */
void scale(Point *p, double k);       /* comparte: modifica el de quien llama */
void print(const Person *p);          /* comparte sin copiar, y promete no modificar */
```

| Pasaje | Se copia | Puede modificar al original | Conviene para |
|---|---|---|---|
| `T x` | Todo el struct | No | Structs chicos que sólo se leen (`Point`) |
| `T *x` | Una dirección | Sí | Modificar |
| `const T *x` | Una dirección | No | Structs grandes que sólo se leen |

Una función también puede **devolver** un struct por valor. Es seguro porque se copia, a diferencia de devolver un puntero a una variable local.

### 5. Dónde vive cada cosa

```c
Person global = {"Jack", 18, 180};        /* zona de datos: todo el programa */

void f(void) {
    Person local = {"John", 21, 170};     /* stack: mientras f se ejecuta */
    Person *heap = malloc(sizeof *heap);  /* el puntero en el stack, el struct en el heap */
    free(heap);
}
```

El [tema 06](../06-dynamic-memory/README.md) trata el heap.

### 6. Tamaño y relleno

```c
struct Mixed { char c; int i; };   /* sizeof == 8, no 5 */
```

El compilador agrega bytes de relleno (*padding*) para que cada campo quede alineado. Por eso el tamaño de un struct se pregunta con `sizeof` y no se calcula sumando.

### 7. `enum` y `union`

```c
typedef enum { SHAPE_CIRCLE, SHAPE_RECTANGLE } ShapeKind;   /* 0, 1 */

typedef struct {
    ShapeKind kind;            /* la etiqueta: qué campo de la unión vale */
    union {
        struct { double radius; } circle;
        struct { double width, height; } rectangle;
    } as;
} Shape;
```

- Un `enum` es una lista de constantes enteras con nombre.
- Los campos de una `union` comparten la misma memoria: mide lo que su campo más grande y guarda uno solo a la vez.
- Una **unión etiquetada** (`kind` + `union`) es la forma de C de escribir un `enum` con datos de Rust o un tipo algebraico de Haskell. La diferencia es que nada obliga a mirar `kind` antes de leer: leer el campo equivocado da basura.

```rust
enum Shape { Circle { radius: f64 }, Rectangle { width: f64, height: f64 } }   // Rust
```

```haskell
data Shape = Circle Double | Rectangle Double Double                              -- Haskell
```

## Errores típicos

| Escribís | Pasa | Corrección |
|---|---|---|
| `p.name = "Ana";` | No compila: un arreglo no se asigna | `strcpy` o `snprintf` |
| `strncpy(p.name, s, sizeof p.name)` con `s` largo | No escribe el `'\0'` | `snprintf(p.name, sizeof p.name, "%s", s)` |
| `q.x` con `q` puntero | No compila | `q->x` |
| `*q.x` | Se lee `*(q.x)` | `(*q).x` o `q->x` |
| Pasar un struct por valor para modificarlo | Se modifica la copia | Pasá un puntero |
| `if (a == b)` con structs | No compila | Compará campo por campo |
| Leer un campo de la `union` que no corresponde | Basura | Mirá la etiqueta primero (`switch`) |

## Preguntas de teoría

**1.** ¿Qué imprime?

```c
typedef struct { int values[3]; } Box;
void change(Box b) { b.values[0] = 99; }

Box box = {{1, 2, 3}};
change(box);
printf("%d\n", box.values[0]);
```

<details><summary>Respuesta</summary>

`1`. `change` recibe una copia del struct, **con su arreglo adentro**. Es distinto de pasar un arreglo suelto, que decae a puntero y sí se modificaría. Con `void change(Box *b)` y `b->values[0] = 99` sí cambiaría.
</details>

**2.** `struct Person { char name[50]; ... }` contra `struct Person { char *name; ... }`. ¿Qué pasa con `Person b = a;` en cada caso?

<details><summary>Respuesta</summary>

Con el arreglo, `b` recibe una copia de los 50 bytes: cada uno tiene su nombre. Con el puntero, `b.name` y `a.name` apuntan al mismo texto: modificar uno se ve en el otro y, si el texto se reservó con `malloc`, hay que decidir quién lo libera. Liberarlo desde los dos es un *double free*.
</details>

**3.** ¿Por qué conviene `void print(const Person *p)` en lugar de `void print(Person p)`?

<details><summary>Respuesta</summary>

`Person` mide más de 50 bytes, y pasarlo por valor los copia en cada llamada. Con un puntero se copian 8 bytes. `const` mantiene la garantía que daba la copia: la función no puede modificar a la persona.
</details>

**4.** ¿Cuánto mide `struct { char c; int i; char d; }`? ¿Y si se reordenan los campos como `int i; char c; char d;`?

<details><summary>Respuesta</summary>

Con alineación de 4 bytes para `int`: el primero mide 12 (1 + 3 de relleno + 4 + 1 + 3 de relleno al final) y el segundo 8 (4 + 1 + 1 + 2 de relleno). El estándar no fija los números: dependen de la plataforma. Por eso se usa `sizeof`.
</details>

**5.** ¿Qué ventaja tiene el `enum` de Rust sobre la unión etiquetada de C?

<details><summary>Respuesta</summary>

En Rust no se puede leer el dato de una variante sin hacer `match` sobre ella, y el `match` tiene que cubrir todos los casos. En C, `kind` y `as` son campos independientes: se puede leer `as.circle` de un rectángulo, olvidarse de un caso en el `switch` o cambiar `kind` sin cambiar los datos. El compilador no lo impide (aunque `-Wall` avisa si un `switch` sobre un `enum` no cubre todos los casos).
</details>

## Ejercicios

Consignas completas en [`exercises.c`](exercises.c). Los tipos están en [`exercises.h`](exercises.h).

| # | Nivel | Ejercicio | Practicás |
|---|---|---|---|
| 1 | ★ | `point_add`, `point_distance` | Recibir y devolver structs por valor |
| 2 | ★ | `point_scale`, `point_translate` | `->` para modificar |
| 3 | ★ | `make_person` | Copiar una cadena a un arreglo de un struct |
| 4 | ★★ | `tallest`, `print_person` | Arreglos de structs, `const T *` |
| 5 | ★★ | `sort_by_age` | Copiar structs con `=`, orden estable |
| 6 | ★★ | `rect_area`, `rect_contains`, `bounding_box` | Structs anidados |
| 7 | ★★ | `smallvec_append`, `smallvec_push` | Copia contra puntero, con un arreglo adentro |
| 8 | ★★★ | `fraction_make`, `fraction_add`, `fraction_compare` | Invariantes, overflow en las cuentas |
| 9 | ★★★ | `shape_area`, `shape_perimeter` | `enum` + `union` etiquetada |

## Cómo correr

```powershell
cd C:\Projects\leng-prog\c
.\test.ps1 05-structs
.\test.ps1 05-structs ej8
.\test.ps1 05-structs -Solutions
```

## Para defender en un examen

- Un struct se copia entero al asignarlo, pasarlo o devolverlo, incluidos los arreglos que contiene.
- Un puntero a struct comparte el dato. `p->campo` es `(*p).campo`.
- Para leer un struct grande sin copiarlo: `const T *`.
- La unión etiquetada es el equivalente manual del `enum` de Rust y de los tipos algebraicos de Haskell, sin la verificación del compilador.
