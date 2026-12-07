# 06 · Memoria dinámica

> Clases [C-01](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/C-01.md) y [C-02](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/C-02.md) (*Memory Allocation in C*) · [Memory-Managment](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/Memory-Managment.md) · [Guía 1](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/guide-1.md) (arreglo dinámico) · [Guía 2](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/guide-2.md) (`realloc`, concatenar)

Hasta ahora, cada dato tenía un tamaño conocido al compilar y vivía mientras su función estaba activa. `malloc` reserva memoria del tamaño que se decida en ejecución y que vive hasta que alguien la libere con `free`. Ese "alguien" es el problema: C no lleva la cuenta.

## Qué tenés que dominar

- Las cuatro zonas de memoria y qué vive en cada una.
- `malloc`, `calloc`, `realloc` y `free`: qué devuelven y cuándo fallan.
- Quién es dueño de cada bloque y quién lo libera.
- El patrón correcto de `realloc` y por qué `p = realloc(p, n)` pierde memoria.
- Liberar todo lo reservado cuando una reserva falla a mitad de camino.

## Teoría

### 1. Zonas de memoria

| Zona | Qué guarda | Cuánto vive |
|---|---|---|
| **Texto** | El código del programa | Todo el programa (sólo lectura) |
| **Datos** | Variables globales y `static`, literales | Todo el programa |
| **Stack** | Variables locales y parámetros | Mientras la función se ejecuta |
| **Heap** | Lo reservado con `malloc` | Hasta el `free` |

```c
struct Item { int id; int qty; };
struct Item global = {1, 1};                     /* datos */

void test(void) {
    int a = 10;                                  /* stack */
    struct Item item = {10, 10};                 /* stack */
    struct Item *item2 = malloc(sizeof *item2);  /* item2 en el stack, el Item en el heap */
    struct Item *item3 = item2;                  /* otro puntero al MISMO Item */
    free(item2);                                 /* item3 queda colgando */
}                                                /* el stack se descarta; el heap no */
```

En Java el `Item` quedaría en el heap hasta que el recolector de basura vea que nadie lo usa. En Rust, `Box<Item>` tiene un único dueño y se libera solo cuando el dueño sale de scope. En C, si nadie llama a `free`, queda reservado hasta que termine el programa.

### 2. Las cuatro funciones

```c
int *a = malloc(n * sizeof *a);        /* n enteros, con basura */
int *b = calloc(n, sizeof *b);         /* n enteros en 0 (y revisa el overflow de n * tamaño) */
int *c = realloc(a, 2 * n * sizeof *c);/* agranda (o achica) un bloque, conservando el contenido */
free(c);                               /* devuelve el bloque al heap */
```

- Las tres primeras devuelven `NULL` si no pudieron reservar. Hay que revisarlo **siempre**.
- `sizeof *a` en lugar de `sizeof(int)`: si cambia el tipo de `a`, el tamaño sigue siendo correcto.
- `free(NULL)` no hace nada. `free` de algo que no vino de `malloc`, o liberar dos veces, es comportamiento indefinido.
- En C no hace falta el cast `(int *)` delante de `malloc`: `void *` se convierte solo. (En C++ sí hace falta, por eso aparece en muchos ejemplos, como en la clase.)

### 3. `realloc`

```c
int *grown = realloc(a, new_n * sizeof *grown);
if (grown == NULL) {
    /* a sigue siendo válido y sigue siendo nuestro */
    return false;
}
a = grown;      /* recién ahora */
```

- Si puede agrandar el bloque en el lugar, devuelve la misma dirección. Si no, reserva otro, **copia** el contenido, libera el viejo y devuelve la nueva dirección.
- Por eso, después de un `realloc` exitoso, **cualquier otro puntero al bloque viejo queda colgando**. Es el mismo bug que Rust evita con la regla de préstamos al hacer `push` en un `Vec` mientras hay una referencia a un elemento.
- `a = realloc(a, n)` es un error clásico: si falla, devuelve `NULL`, se pisa la única referencia al bloque y queda una fuga.

### 4. Quién libera

C no tiene ownership en el lenguaje, así que se documenta:

- "Devuelve una cadena nueva": quien llama la libera con `free`.
- "Devuelve un puntero dentro de `s`": no se libera, y vale mientras viva `s`.
- Las estructuras con varios bloques traen su propia función de liberar (`free_matrix`, `vec_free`, `free_strings`), que conoce el orden correcto.

Si una función reserva varios bloques y falla a mitad de camino, tiene que liberar los que ya reservó antes de devolver `NULL`. Si no, hay una fuga que sólo aparece cuando falta memoria, y es muy difícil de encontrar.

### 5. Overflow en el tamaño

```c
int *table = malloc(rows * cols * sizeof *table);   /* rows * cols puede dar la vuelta */
```

Si la multiplicación no entra en un `size_t`, da la vuelta y se reserva un bloque **chico**. Las escrituras posteriores desbordan. Antes de multiplicar se compara: `if (cols != 0 && rows > SIZE_MAX / cols / sizeof *table) return NULL;`. `calloc(n, size)` hace esa verificación sola.

### 6. Aritmética mínima

`p + i` es la dirección del elemento `i` (igual que `&p[i]`), como se vio en la clase C-01. Sirve para copiar con `memcpy(result + used, s, length)`. El [tema 09](../09-pointer-arithmetic/README.md) lo trata en detalle.

## Errores típicos

| Escribís | Pasa | Corrección |
|---|---|---|
| `malloc(strlen(s))` | Falta el lugar del `'\0'`: desborda por 1 | `malloc(strlen(s) + 1)` |
| `malloc(n)` para `n` enteros | Reserva `n` bytes, no `n` enteros | `malloc(n * sizeof *p)` |
| No revisar `NULL` | El primer acceso se cae | `if (p == NULL) return ...;` |
| `p = realloc(p, n)` | Fuga si falla | Variable temporal |
| Usar `p` después de `free(p)` | *Use after free* | `p = NULL` después del `free` |
| `free` de cada fila **después** de liberar el arreglo de filas | Lee memoria liberada | Primero las filas |
| Olvidar liberar al fallar a mitad de camino | Fuga | Liberar lo reservado antes de devolver `NULL` |

## Preguntas de teoría

**1.** (Memory-Managment) Para cada variable, ¿en qué zona vive y cuándo deja de existir?

```c
int counter = 0;
void f(void) {
    static int calls = 0;
    int local = 5;
    char *text = "hola";
    int *heap = malloc(sizeof *heap);
    calls++;
}
```

<details><summary>Respuesta</summary>

- `counter`: datos, todo el programa.
- `calls`: datos (por ser `static`), todo el programa: conserva su valor entre llamadas.
- `local`: stack, hasta que `f` vuelve.
- `text`: el puntero está en el stack. El literal `"hola"`, en la zona de datos de sólo lectura.
- `heap`: el puntero está en el stack y el entero, en el heap. El puntero desaparece al volver, pero el bloque queda reservado: como nadie lo libera, es una **fuga**.
</details>

**2.** ¿Qué diferencia hay entre `malloc(n * sizeof(int))` y `calloc(n, sizeof(int))`?

<details><summary>Respuesta</summary>

`calloc` pone la memoria en cero y verifica que `n * sizeof(int)` no desborde (si desborda, devuelve `NULL`). `malloc` deja basura y recibe el tamaño ya multiplicado: si la multiplicación dio la vuelta, reserva menos de lo pedido.
</details>

**3.** Después de este código, ¿qué vale `*first`?

```c
int *v = malloc(4 * sizeof *v);
v[0] = 7;
int *first = &v[0];
int *grown = realloc(v, 1000 * sizeof *grown);
if (grown != NULL) v = grown;
```

<details><summary>Respuesta</summary>

No se sabe: es comportamiento indefinido. Si `realloc` movió el bloque, `first` apunta a memoria liberada. Hay que volver a calcular los punteros después de un `realloc` (o guardar índices en lugar de punteros). En Rust este código no compila: `push` necesita `&mut v` mientras `first` sigue prestado (E0502).
</details>

**4.** ¿Por qué el `Vec` de Rust, el `ArrayList` de Java y el `IntVec` del ejercicio 7 duplican la capacidad en lugar de sumarle 1?

<details><summary>Respuesta</summary>

Porque cada vez que crece, `realloc` puede copiar todo el contenido. Si crece de a 1, n inserciones copian 1 + 2 + … + n elementos: O(n²). Si duplica, las copias suman a lo sumo 2n: O(n) en total, O(1) amortizado por inserción. A cambio se desperdicia hasta la mitad del espacio.
</details>

**5.** Una función devuelve `char *`. ¿Cómo sabés si tenés que liberarlo?

<details><summary>Respuesta</summary>

Por la documentación: el tipo no lo dice. `strdup` devuelve memoria nueva (se libera). `strchr` devuelve un puntero dentro de la cadena que recibió (no se libera). `getenv` devuelve memoria de la biblioteca (no se libera ni se modifica). En Rust la diferencia está en el tipo: `String` (dueño) contra `&str` (préstamo).
</details>

**6.** ¿Qué pasa con la memoria reservada que no se liberó cuando el programa termina?

<details><summary>Respuesta</summary>

El sistema operativo recupera toda la memoria del proceso al terminar. Las fugas importan en programas que corren mucho tiempo (servidores, juegos, sistemas embebidos) o que reservan en un ciclo: la memoria usada crece hasta agotarse.
</details>

## Ejercicios

Consignas completas en [`exercises.c`](exercises.c).

| # | Nivel | Ejercicio | Practicás |
|---|---|---|---|
| 1 | ★ | `create_array`, `even_numbers` | `malloc`, `sizeof *p`, revisar `NULL` |
| 2 | ★ | `my_strdup` | El `+ 1` del `'\0'` |
| 3 | ★★ | `concat` | Casos borde (`NULL`, vacía) |
| 4 | ★★ | `grow_array` | El patrón de `realloc`, overflow en el tamaño |
| 5 | ★★ | `repeat`, `join` | Calcular el tamaño antes de reservar |
| 6 | ★★ | `make_matrix`, `free_matrix` | Varios bloques, liberar a mitad de camino |
| 7 | ★★★ | `vec_init`, `vec_push`, `vec_pop`, `vec_free` | Capacidad que se duplica, falla sin efectos |
| 8 | ★★★ | `split`, `free_strings` | Arreglo de cadenas nuevas, limpieza ante fallas |
| 9 | ★★★ | `read_line` | Buffer que crece mientras se lee |

Las pruebas usan `tk_fail_alloc(k)` para que falle la reserva número `k` y revisan que tu función no deje bloques sin liberar.

## Cómo correr

```powershell
cd C:\Projects\leng-prog\c
.\test.ps1 06-dynamic-memory
.\test.ps1 06-dynamic-memory ej7
.\test.ps1 06-dynamic-memory -Solutions
```

## Para defender en un examen

- Stack: automático y limitado al scope. Heap: manual y vive hasta `free`.
- Toda reserva puede fallar. Si falla a mitad de camino, se libera lo que ya se había reservado.
- `realloc` puede mover el bloque: los punteros viejos quedan colgando. Se usa siempre una variable temporal.
- C no sabe quién es dueño de un bloque: se documenta. Rust lo pone en el tipo (`Box`, `Vec`, `String`) y lo verifica al compilar. Java lo resuelve con un recolector de basura en ejecución.
