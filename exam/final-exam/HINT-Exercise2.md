# HINT: Ejercicio 2 (reservar, usar y liberar memoria dinámica)

> Esto es una pista, no la resolución. Los ejemplos usan **`double`** (y el valor `3.14`) a propósito,
> para que vos armes la versión con `int` y `111` en `Exercise2.c`.

---

## 0. La consigna, desarmada

> *"Reservá memoria para un int, comprobá la reserva, guardá 111 e imprimí el valor y la dirección.
> Liberá la memoria y evitá que la variable del puntero siga apuntando al bloque liberado.
> ¿Qué sucede si existe otra copia del puntero?"*

| Frase de la consigna | Qué significa | Herramienta en C |
|---|---|---|
| reservá memoria para un int | pedirle al **heap** un bloque del tamaño de un `int` | `malloc` |
| comprobá la reserva | `malloc` puede fallar: verificar antes de usar | comparar con `NULL` |
| guardá 111 | escribir **dentro del bloque**, no en el puntero | desreferenciar: `*p = ...` |
| imprimí el valor y la dirección | el contenido del bloque y dónde está el bloque | `%d` con `*p`, `%p` con `p` |
| liberá la memoria | devolver el bloque al sistema | `free` |
| evitá que siga apuntando al bloque liberado | que la variable no quede "colgando" | `p = NULL` |
| ¿qué pasa con otra copia? | pregunta teórica: **dangling pointer** | (se responde por escrito) |

Son **6 pasos de código + 1 pregunta teórica**. El orden de los pasos importa.

---

## 1. Dos zonas de memoria, dos direcciones

Al hacer `malloc` aparecen **dos cosas distintas** en dos zonas distintas:

```
        STACK (variables de main)                 HEAP (memoria dinámica)
       ┌──────────────────────┐                ┌──────────────────────┐
 0x7ffc│ pd = 0x5a10  ────────┼───────────────▶│        3.14          │ 0x5a10
       └──────────────────────┘                └──────────────────────┘
        la variable puntero                      el bloque reservado
        (8 bytes, vive hasta                     (sizeof(double) bytes, vive
         que termina main)                        hasta que hagas free)
```

| Expresión | ¿Qué es? | ¿Es lo que pide la consigna? |
|---|---|---|
| `pd` | la dirección **del bloque** en el heap | ✅ "la dirección" |
| `*pd` | el **valor** guardado en el bloque (`3.14`) | ✅ "el valor" |
| `&pd` | la dirección **de la variable puntero** (en el stack) | ❌ es otra cosa |

Es la misma trampa que en el ejercicio 1: el puntero es una variable más y tiene su propia dirección.

Más teoría en [`c/06-dynamic-memory/README.md`](../../c/06-dynamic-memory/README.md), sección *1. Zonas de memoria*.

---

## 2. `malloc`: qué recibe y qué devuelve

```c
#include <stdlib.h>          // malloc y free viven acá

void *malloc(size_t size);   // firma (no la escribís, ya está en stdlib.h)
```

- **Recibe** una cantidad de **bytes**. No sabe de tipos: vos le decís cuánto.
- **Devuelve** una **dirección** (`void *`, "puntero a cualquier cosa") o `NULL` si no pudo reservar.

Lo que devuelve es una dirección, así que **hay que guardarlo en un puntero**:

```c
double *pd = malloc(sizeof(double));   // ✅ puntero a double
double  d  = malloc(sizeof(double));   // ❌ guarda una dirección en un double: no compila
```

### ¿Cuántos bytes pedir?

| Expresión | Cuánto vale (máquina típica de 64 bits) | ¿Correcto? |
|---|---|---|
| `sizeof(double)` | 8 | ✅ tamaño del tipo apuntado |
| `sizeof *pd` | 8 | ✅ lo mismo, y sigue bien si cambiás el tipo de `pd` |
| `sizeof(pd)` | 8 | ⚠️ es el tamaño **del puntero**: acá coincide de casualidad |

Pensá cuál de las tres te sirve con `int` y por qué la tercera estaría mal
(pista: comparalo con lo que mediste en el ejercicio 1).

### ¿Hace falta el cast `(double *)malloc(...)`?

En C **no**: `void *` se convierte solo a cualquier puntero. En C++ sí es obligatorio.
Podés ponerlo o no, pero sabé justificarlo.

---

## 3. "Comprobá la reserva"

`malloc` devuelve `NULL` cuando no hay memoria disponible. Usar `*pd` con `pd == NULL`
es **comportamiento indefinido** (en la práctica, casi siempre un *segmentation fault*).

La forma de la comprobación:

```c
if (pd == NULL) {
    fprintf(stderr, "no se pudo reservar memoria\n");
    return 1;            // salir con código de error (o EXIT_FAILURE)
}
```

La comprobación va **inmediatamente después** de `malloc` y **antes** de escribir en el bloque.

---

## 4. Guardar e imprimir

Escribir en el bloque es desreferenciar el puntero:

```c
*pd = 3.14;    // ✅ escribe 3.14 DENTRO del bloque
pd  = 3.14;    // ❌ intenta cambiar la dirección guardada en pd
```

Con `int`, la versión incorrecta `p = 111;` da un **warning** (en GCC 14 o posterior, un **error**).
Si compila, hace algo grave: `p` pasa a apuntar a la dirección `111` y perdés la única referencia
al bloque (fuga de memoria).

Para imprimir (fragmento con `double`):

```c
printf("valor     = %f\n", *pd);           // %f para double; con int usás %d
printf("direccion = %p\n", (void *)pd);    // %p espera void *: de ahí el cast
```

Fijate que la dirección impresa suele ser bastante distinta de las del ejercicio 1
(que estaban en el stack o eran globales): esta está en el **heap**.

---

## 5. Liberar y "evitar que siga apuntando"

`free(pd)` devuelve el bloque, **pero no toca `pd`**: la variable sigue guardando la misma dirección.
Eso es un **puntero colgante** (*dangling pointer*).

```
ANTES de free             DESPUÉS de free(pd)          DESPUÉS de pd = NULL
pd ──▶ [ 3.14 ]           pd ──▶ [ ??? ] (liberado)    pd = NULL    [ ??? ] (liberado)
```

Por eso la consigna pide un paso extra: asignarle `NULL` a la variable después del `free`.
Ventajas de dejarla en `NULL`:

- Un uso posterior (`*pd`) sigue siendo un error, pero en la práctica falla de forma **visible**
  (segfault inmediato) en lugar de leer basura en silencio.
- `free(NULL)` no hace nada, así que un segundo `free(pd)` por error deja de ser un *double free*.
- Podés preguntar `if (pd != NULL)` para saber si todavía es válido.

Ojo con el orden: `pd = NULL; free(pd);` está mal. ¿Por qué? (¿qué bloque se libera ahí?)

Y no uses `*pd` después del `free` "para ver qué quedó": eso ya es comportamiento indefinido,
aunque en tu máquina parezca funcionar.

---

## 6. La pregunta teórica: "¿Qué sucede si existe otra copia del puntero?"

Imaginá que antes del `free` alguien hizo una copia:

```c
double *pd    = malloc(sizeof *pd);
double *copia = pd;        // copia la DIRECCIÓN, no el bloque
```

```
pd    ──┐
        ├──▶ [ 3.14 ]   ← un solo bloque, dos punteros
copia ──┘
```

Ahora hacés `free(pd); pd = NULL;`. Preguntas para armar tu respuesta:

1. `pd = NULL` modifica **una variable**. ¿Qué vale `copia` después de esa línea?
2. Dibujá el diagrama de arriba después del `free` y del `= NULL`. ¿A qué apunta `copia`?
3. ¿Qué pasa si después se lee o escribe `*copia`? ¿Cómo se llama ese error?
4. ¿Y si alguien hace `free(copia)`? ¿Cómo se llama ese error?
5. Entonces, `p = NULL`, ¿protege **todas** las referencias al bloque o solo una?
6. ¿Puede el compilador de C detectar esto? ¿Qué herramienta sí lo detecta en tiempo de ejecución?
   (mirá la sección *3. Herramientas* de [`c/08-memory-errors/README.md`](../../c/08-memory-errors/README.md))

**Conexión con el resto del final:** los ejercicios 5, 6 y 7 son de Rust. Pensá cómo el
*ownership* (un único dueño, `free` automático al salir del alcance) y el *borrow checker*
impiden en **tiempo de compilación** justo el problema de esta pregunta.
La sección *5. ¿Y Rust?* de [`c/08-memory-errors/README.md`](../../c/08-memory-errors/README.md) te sirve de puente.

---

## 7. Esqueleto para completar

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    // 1. Reservar: un puntero a int que reciba lo que devuelve malloc.
    //    ¿Cuántos bytes? (sección 2)

    // 2. Comprobar: si es NULL, mensaje de error y salir con código != 0.

    // 3. Guardar 111 DENTRO del bloque (no en el puntero).

    // 4. Imprimir el valor (%d) y la dirección del bloque (%p con cast a void *).

    // 5. Liberar el bloque.

    // 6. Anular el puntero.

    return 0;
}
```

Preguntas de control (sin respuesta acá):

1. ¿Qué tipo tiene la variable que recibe lo que devuelve `malloc`?
2. Si imprimís `p` y `&p` con `%p`, ¿cuál de las dos es la dirección del heap?
3. ¿Qué pasaría si te olvidás el `free`? ¿Se nota en un programa tan corto? ¿Y en uno que corre días?
4. Si ejecutás el programa dos veces, ¿se imprime la misma dirección? ¿Por qué podría cambiar?

---

## 8. Notas sobre tu `Exercise2.c` actual

```c
int a = malloc(sizeof(int));
```

- **Está fuera de `main`.** Es el mismo error del ejercicio 1: una variable global solo
  admite inicializadores constantes, y `malloc` es una llamada que ocurre en tiempo de ejecución.
  Todo el código tiene que ir dentro de `int main(void) { ... }`.
- **`a` es `int`, pero `malloc` devuelve una dirección.** Tiene que ser un puntero a `int`.
  Además, en tu máquina `int` ocupa 4 bytes y un puntero 8 (lo mediste en el ejercicio 1):
  meter una dirección en un `int` puede **cortarla a la mitad**.
- **Faltan los `#include`**: `<stdlib.h>` para `malloc`/`free` y `<stdio.h>` para `printf`.
- `sizeof(int)` está bien: es el tamaño del tipo apuntado.
