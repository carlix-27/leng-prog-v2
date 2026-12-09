# 04 · Punteros

> Clase [C-01](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/C-01.md) (*Introduction to Pointers*, *A more complex example*) · [Memory-Managment](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/Memory-Managment.md)

Un puntero es una variable que guarda una **dirección de memoria**. Con punteros, una función puede modificar variables de quien llama, devolver más de un resultado y recorrer estructuras. También es la fuente de casi todos los errores de C. Este tema es la base de los temas 06 a 09.

## Qué tenés que dominar

- `&x` (la dirección de `x`) y `*p` (lo que hay en la dirección que guarda `p`).
- Por qué `swap(int a, int b)` no funciona y `swap(int *a, int *b)` sí.
- Parámetros de salida: devolver varios resultados escribiendo en punteros.
- `NULL`, punteros sin inicializar y qué pasa al desreferenciarlos.
- Punteros a punteros (`int **`), y seguir una traza como la de la clase.
- Dónde va `const`: `const int *p` contra `int *const p`.

## Teoría

### 1. Direcciones

La memoria es una fila de bytes numerados. Cada variable ocupa algunos bytes a partir de una dirección.

```c
int a = 10;
int *p = &a;      /* p guarda la dirección de a: "p apunta a a" */
printf("%d %p %d\n", a, (void *)p, *p);   /* 10 0x7ffd... 10 */
*p = 11;          /* escribe en la dirección de a: ahora a == 11 */
```

```
   a              p
┌──────┐      ┌──────────┐
│  11  │ ◄─── │ &a       │
└──────┘      └──────────┘
```

- En una declaración, `*` dice "es un puntero": `int *p`. En una expresión, `*p` es "lo apuntado".
- `int *p, q;` declara **un** puntero (`p`) y un `int` (`q`). El `*` va con cada nombre.
- Un puntero mide lo mismo sin importar a qué apunte (8 bytes en 64 bits). El tipo (`int *`, `char *`) le dice al compilador cómo interpretar lo apuntado.
- Las direcciones se imprimen con `%p` y un cast a `void *`. La clase usa `%d`, que es incorrecto: una dirección de 64 bits no entra en un `int`.

### 2. `NULL` y punteros inválidos

```c
int *p = NULL;     /* no apunta a nada: se puede preguntar if (p == NULL) */
*p = 3;            /* comportamiento indefinido: en la práctica, SIGSEGV */

int *q;            /* sin inicializar: apunta a cualquier lado */
*q = 3;            /* comportamiento indefinido: puede pisar cualquier cosa */
```

`NULL` es un valor que se puede **preguntar**. Un puntero sin inicializar, no. Por eso los punteros se inicializan siempre, aunque sea con `NULL`.

### 3. Pasar direcciones a funciones

En C todo se pasa por valor. Para que una función modifique una variable de quien llama, recibe su dirección:

```c
void swap(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

int x = 1, y = 2;
swap(&x, &y);       /* x == 2, y == 1 */
```

Los punteros `a` y `b` **también** son copias: la función no puede cambiar a dónde apuntan los punteros de quien llama. Sí puede cambiar lo apuntado.

### 4. Parámetros de salida

Una función devuelve un solo valor. Las demás salidas se escriben en punteros que pasa quien llama:

```c
bool divide(int a, int b, int *quotient, int *remainder);

int q, r;
if (divide(17, 5, &q, &r)) printf("%d %d\n", q, r);   /* 3 2 */
```

Es el patrón de `scanf` y de casi toda la biblioteca de C: el valor de retorno dice si salió bien, y los resultados vuelven por punteros. Dos convenciones útiles:

- Si la función falla, no toca las salidas (o lo documenta).
- Una salida opcional puede ser `NULL`: la función pregunta antes de escribir.

### 5. Punteros a punteros

Un `int **` guarda la dirección de un `int *`. Hace falta cuando una función tiene que cambiar **a dónde apunta** un puntero de quien llama: por ejemplo, el tope de una pila ([tema 07](../07-linked-structures/README.md)).

```c
int a = 10, b = 15;
int *p = &a;
int **q = &p;     /* q apunta a p */
**q = 20;         /* *q es p, **q es a: ahora a == 20 */
*q = &b;          /* cambia p: ahora p apunta a b */
```

```
   q              p              a / b
┌──────┐      ┌──────┐      ┌──────┐
│  &p  │ ───► │  &b  │ ───► │  15  │  b
└──────┘      └──────┘      └──────┘
```

### 6. `const` y punteros

| Declaración | Se puede cambiar `*p` | Se puede cambiar `p` | Se lee |
|---|---|---|---|
| `int *p` | Sí | Sí | puntero a int |
| `const int *p` | No | Sí | puntero a int constante |
| `int *const p` | Sí | No | puntero constante a int |
| `const int *const p` | No | No | ambas cosas |

Truco: se lee de derecha a izquierda. Un parámetro `const int a[]` (o `const int *a`) promete que la función no modifica el arreglo.

### 7. Devolver punteros

Una función puede devolver un puntero **a algo que siga vivo** después de que termine: un elemento del arreglo que recibió, memoria de `malloc` o una variable global. Nunca a una variable local suya:

```c
int *bad(void) {
    int x = 7;
    return &x;     /* x deja de existir al volver: el puntero queda colgando */
}
```

GCC avisa (`-Wreturn-local-addr`). Se vuelve a ver en el [tema 08](../08-memory-errors/README.md).

### 8. Comparación con Java y Rust

- Las referencias de Java son punteros sin aritmética, que nunca quedan colgando gracias al recolector de basura. Además, no se puede obtener la dirección de una variable local.
- `&` y `&mut` de Rust son punteros que el compilador verifica: nunca son nulos, nunca quedan colgando y no hay dos `&mut` al mismo dato. El `int *` de C no tiene ninguna de esas garantías.

## Errores típicos

| Escribís | Pasa | Corrección |
|---|---|---|
| `int *p; *p = 5;` | Escribe en una dirección basura | Inicializá `p` con una dirección válida |
| `swap(x, y)` con `swap(int *, int *)` | Pasa los valores como si fueran direcciones (`-Wall` avisa) | `swap(&x, &y)` |
| `p = 5` en lugar de `*p = 5` | Cambia la dirección, no el valor | `*p = 5` |
| `int *p, q;` pensando en dos punteros | `q` es un `int` | `int *p, *q;` |
| `*p++` para incrementar el valor | Avanza el puntero (precedencia) | `(*p)++` |
| Devolver `&local` | Puntero colgando | Devolvé el valor, o reservá con `malloc` |
| No revisar `NULL` en una salida opcional | `*NULL = ...`: el programa se cae | `if (p != NULL)` |

## Preguntas de teoría

**1.** (Clase C-01) Seguí la traza y escribí `a` y `b` después de cada `printf`.

```c
int a, b, *p, **q;
a = 10; b = 15;
p = &a;
printf("a = %d b = %d\n", a, b);
*p = 11;
q = &p;
p = &b;
**q = 20;
printf("a = %d b = %d\n", a, b);
*q = p + 1;
**q = 40;
printf("a = %d b = %d\n", a, b);
```

<details><summary>Respuesta</summary>

1. `a = 10 b = 15`.
2. `*p = 11` cambia `a`. `q = &p` y después `p = &b`: `q` sigue apuntando a `p`, que ahora apunta a `b`. `**q = 20` cambia `b`. Imprime `a = 11 b = 20`.
3. `*q = p + 1` hace que `p` apunte "un `int` después de `b`". En la clase eso resultó ser `a`, y se imprimió `a = 40 b = 20`. **Pero es comportamiento indefinido**: `b` no es un arreglo, así que `&b + 1` no se puede desreferenciar, y el compilador no está obligado a ubicar `a` justo después de `b`. Con otra compilación puede pisar otra cosa o no compilar igual.
</details>

**2.** ¿Por qué esta versión de `swap` no intercambia nada?

```c
void swap(int *a, int *b) {
    int *tmp = a;
    a = b;
    b = tmp;
}
```

<details><summary>Respuesta</summary>

Intercambia los **punteros locales** `a` y `b`, que son copias de las direcciones que pasó quien llama. Las variables apuntadas no cambian. Para intercambiar los valores hay que escribir en `*a` y `*b`.
</details>

**3.** ¿Qué diferencia hay entre `const int *p` e `int *const p`? ¿Cuál conviene para un parámetro que sólo se lee?

<details><summary>Respuesta</summary>

`const int *p`: no se puede modificar lo apuntado (`*p = 1` no compila), pero `p` puede apuntar a otra cosa. `int *const p`: `p` no puede cambiar de dirección, pero sí se puede modificar `*p`. Para un parámetro de sólo lectura conviene `const int *p`: documenta y hace cumplir que la función no modifica los datos de quien llama.
</details>

**4.** ¿Por qué `scanf("%d", &n)` necesita `&` pero `scanf("%s", buffer)` no (con `char buffer[50]`)?

<details><summary>Respuesta</summary>

`scanf` necesita una dirección para escribir. `&n` es la dirección de `n`. `buffer` es un arreglo, y un arreglo usado en una expresión decae a la dirección de su primer elemento: ya es un `char *`. (Además, `%s` sin ancho puede desbordar `buffer`: lo correcto es `%49s`.)
</details>

**5.** ¿Qué tiene de malo esta función? ¿Por qué a veces "funciona"?

```c
int *make_counter(void) {
    int count = 0;
    return &count;
}
```

<details><summary>Respuesta</summary>

Devuelve la dirección de una variable local. Cuando la función termina, su espacio en el stack queda libre y la próxima llamada lo reutiliza. A veces "funciona" porque nadie pisó todavía esa zona, pero es comportamiento indefinido. GCC incluso reemplaza el valor devuelto por `NULL`. Si el contador tiene que sobrevivir, se reserva con `malloc` (y quien llama lo libera) o lo pasa quien llama por puntero.
</details>

**6.** ¿Para qué sirve un `int **` como parámetro? Dá un ejemplo.

<details><summary>Respuesta</summary>

Para que la función pueda cambiar a dónde apunta un `int *` de quien llama. Por ejemplo, `swap_pointers(int **a, int **b)`, o una función que avanza un cursor sobre un texto. En el [tema 07](../07-linked-structures/README.md), `push(Stack s, int v)` con `Stack` igual a `struct Node **`: la pila cambia de tope, y el tope es un puntero que guarda quien llama.
</details>

## Ejercicios

Consignas completas en [`exercises.c`](exercises.c).

| # | Nivel | Ejercicio | Practicás |
|---|---|---|---|
| 1 | ★ | `swap` | `&` y `*` |
| 2 | ★ | `increment_by`, `min_max` | Modificar y devolver por punteros |
| 3 | ★★ | `divide` | Retorno de éxito y salidas opcionales (`NULL`) |
| 4 | ★★ | `sort3` | Pasar un puntero que ya tenés a otra función |
| 5 | ★★ | `find_first`, `max_element` | Devolver un puntero a un elemento |
| 6 | ★★ | `swap_pointers`, `point_to_larger` | `int **` |
| 7 | ★★ | `add_minutes` | Leer y escribir por punteros, `%` con negativos |
| 8 | ★★★ | `str_to_int` | Validar, overflow, no tocar la salida si falla |
| 9 | ★★★ | `parse_time` | Validar todo antes de escribir |

## Trazas de valores

En [`value-pointers.c`](value-pointers.c) hay 13 trazas del estilo del ejercicio 3 del final: leés el código, seguís el valor de cada variable línea por línea y escribís qué imprime. No tienen tests ni la respuesta en el código. Las tablas completas y las respuestas a las preguntas están en [`solutions/value-pointers.md`](solutions/value-pointers.md).

| # | Nivel | Practicás |
|---|---|---|
| 1 | ★ | `&` y `*` |
| 2 | ★ | `int *p, q;` |
| 3 | ★ | Dos punteros a la misma variable |
| 4 | ★ | `*p = *q` contra `p = q` |
| 5 | ★★ | Comparar punteros contra comparar valores |
| 6 | ★★ | `int **`, como en el final |
| 7 | ★★ | `*p++` contra `(*p)++` |
| 8 | ★★ | Parámetro por valor contra por puntero |
| 9 | ★★ | La función cambia su copia del puntero |
| 10 | ★★ | `int **` como parámetro |
| 11 | ★★★ | Dos parámetros que apuntan a la misma variable |
| 12 | ★★★ | Una función que devuelve un puntero |
| 13 | ★★★ | `int ***` |

Para comprobar una traza **después** de predecirla (cambiá el último número por el de la traza):

```powershell
cd C:\Projects\leng-prog\c
docker run --rm -v "${PWD}:/work" -w /work gcc:14 sh -c "gcc -std=c11 -Wall -Wextra -o build/value-pointers 04-pointers/value-pointers.c && ./build/value-pointers 6"
```

## Tips para analizar trazas de punteros

Sirven para los ejercicios de "¿qué valores quedan?", como los de [`value-pointers.c`](value-pointers.c) o el [ejercicio 4 del segundo parcial](../../exam/second_exam/Exercise4.c).

### Antes de empezar

- **Armá una tabla** con una columna por variable (punteros incluidos) y una fila por línea. Los punteros se anotan según a dónde apuntan (`p1 → a`), no con un número.
- **Dibujá las flechas** de los punteros dobles: `pp → p2 → b`. Si una flecha cambia, tachala y dibujá la nueva.

### Leer cada línea

- **Contá los `*` del lado izquierdo del `=`.** Cada `*` sigue una flecha. La variable a la que llegás es la única que cambia.

  ```c
  int a = 1, b = 2;
  int *p = &a;
  int **pp = &p;

  **pp = 5;   /* 2 flechas: pp → p → a.  Cambia a */
  *pp = &b;   /* 1 flecha:  pp → p.      Cambia p: ahora apunta a b */
  **pp = 7;   /* 2 flechas: pp → p → b.  Cambia b */
  pp = NULL;  /* 0 flechas.              Cambia pp y ningún int */
  ```

- **`*p = ...` modifica una variable aunque su nombre no aparezca.** Es el error más común: dejar `a` sin tocar porque en ningún lado dice `a = ...`. Después de cada línea con `*`, preguntate a qué variable llegaste y anotá el valor en **su** columna.
- **El lado derecho se lee con los valores de ese momento**, o sea, los de la fila anterior de la tabla.
- **Seguí las flechas como están en esa línea, no como estaban al principio.** Si se ejecutó `p2 = &c`, a partir de ahí `**pp` (con `pp = &p2`) llega a `c`, no a `b`.
- **`*(&x)` es `x`**: `&` y `*` se cancelan.

### Llamadas a funciones

- **Escribí qué recibe cada parámetro** antes de leer el cuerpo. Para `mystery(&b, &p1, &a)`: `x = &b`, `y = &p1`, `z = &a`.
- **Traducí cada línea al `main`** reemplazando los parámetros:

  | En la función | Seguís | En el `main` |
  |---|---|---|
  | `*x` | `x → b` | `b` |
  | `*y` | `y → p1` | `p1` |
  | `**y` | `y → p1 → a` | `a` |

- **Un parámetro es una copia.** `y = z` dentro de la función cambia solo la copia local y afuera no pasa nada. `*y = z` sí cambia el puntero de quien llama (`p1`), porque `y` apunta a él.
- **Ojo con los alias.** Dos caminos distintos pueden llegar a la misma variable (en `mystery`, `**y` y `*z` llegan los dos a `a`). Lo que escribís por uno se ve por el otro.
- **Una asignación que "no cambia nada" igual se anota.** En el ejercicio 4, `*y = z` deja `p1 → a` como estaba. Si te acostumbrás a saltearlas, la vez que sí cambian perdés la flecha.

### Al terminar

- **El valor final es el de la última escritura.** Recorré cada columna hasta abajo.
- **Chequeá la coherencia.** Si un resultado se calculó a partir de otro, los dos tienen que salir de la misma tabla. En el ejercicio 4, `b = 55` sale de `20 + 35`, así que `a` tuvo que valer 35 en algún momento: no puede terminar en 10.
- **Recién después corré el código** para comprobar. Si no coincide, buscá la primera fila de la tabla en la que te separaste.

## Cómo correr

```powershell
cd C:\Projects\leng-prog\c
.\test.ps1 04-pointers
.\test.ps1 04-pointers ej6
.\test.ps1 04-pointers -Solutions
```

## Para defender en un examen

- Un puntero guarda una dirección. `&` la obtiene y `*` accede a lo apuntado.
- C pasa todo por valor. Pasar un puntero permite modificar lo apuntado, pero el puntero en sí sigue siendo una copia.
- `NULL` se puede preguntar. Un puntero sin inicializar o colgando, no: usarlo es comportamiento indefinido.
- Hace falta `T **` cuando la función tiene que cambiar a dónde apunta un `T *` de quien llama.
- **Comparación con Rust**: `&T` y `&mut T` son punteros con garantías que el compilador verifica. En C esas garantías dependen de quien escribe el código.
