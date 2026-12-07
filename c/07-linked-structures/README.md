# 07 · Pila, lista enlazada y cola

> Clases [C-01](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/C-01.md) y [C-02](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/C-02.md) (*Implementing a Stack in C*) · [Guía 2](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/guide-2.md) (LinkedList, Sorting, Queue)

Un arreglo es un bloque contiguo. Una lista enlazada son nodos sueltos en el heap, y cada uno guarda la dirección del siguiente. Agregar o sacar un nodo es cambiar un par de punteros, sin mover los demás. Este tema junta structs, punteros, punteros a punteros y memoria dinámica.

## Qué tenés que dominar

- El nodo que se apunta a sí mismo (`struct Node *next`).
- Recorrer una lista sin perder el principio y sin leer memoria liberada.
- Por qué la pila de la clase es `struct Node **`, y la alternativa de envolver el principio en un struct.
- Insertar y eliminar en cualquier posición, incluida la primera.
- Cola con puntero al último para que las dos operaciones cuesten O(1).
- Reordenar enganchando nodos, sin copiar valores.

## Teoría

### 1. El nodo

```c
typedef struct Node {
    int value;
    struct Node *next;     /* NULL en el último */
} Node;
```

Adentro del struct todavía no existe el nombre `Node` (el `typedef` termina después), por eso el campo usa la etiqueta `struct Node`. Un struct no puede contenerse a sí mismo (mediría infinito), pero sí un puntero a sí mismo (mide 8 bytes).

```
head
┌───┐    ┌────┬───┐    ┌────┬───┐    ┌────┬──────┐
│ ●─┼──► │ 10 │ ●─┼──► │ 20 │ ●─┼──► │ 30 │ NULL │
└───┘    └────┴───┘    └────┴───┘    └────┴──────┘
```

### 2. Recorrer

```c
for (Node *node = list->head; node != NULL; node = node->next)
    printf("%d\n", node->value);
```

Para liberar, hay que guardar el siguiente **antes** del `free`:

```c
Node *node = list->head;
while (node != NULL) {
    Node *next = node->next;   /* después de free(node), node->next es memoria liberada */
    free(node);
    node = next;
}
```

### 3. ¿Quién guarda el principio?

`push` tiene que cambiar el primer nodo, que es una variable de quien llama. En C todo se pasa por valor, así que hay dos formas:

```c
/* La de la clase: un puntero al puntero del tope. */
typedef struct Node **Stack;
void push(Stack stack, int value) {
    Node *node = malloc(sizeof *node);
    node->value = value;
    node->next = *stack;       /* el tope anterior */
    *stack = node;             /* cambia la variable de quien llama */
}

/* La de este tema para listas y colas: el principio dentro de un struct. */
typedef struct { Node *head; } List;
bool list_prepend(List *list, int value);   /* cambia list->head */
```

Las dos resuelven lo mismo: la función recibe la dirección de lo que tiene que modificar. Si recibiera `Node *head` por valor, cambiaría su copia.

### 4. El puntero al puntero que hay que cambiar

Eliminar un nodo es hacer que el puntero que lo apunta pase a apuntar al siguiente. Ese puntero es `list->head` para el primero y `anterior->next` para los demás. Con un `Node **` que recorre **los punteros** (no los nodos), los dos casos son el mismo:

```c
for (Node **link = &list->head; *link != NULL; link = &(*link)->next) {
    if ((*link)->value == value) {
        Node *dead = *link;
        *link = dead->next;    /* saltea al nodo: puede ser head o el next de otro */
        free(dead);
        return true;
    }
}
```

Funciona igual para agregar al final (`while (*link) link = &(*link)->next; *link = node;`) y para insertar ordenado.

### 5. Cola

```
front                          back
  │                              │
  ▼                              ▼
┌───┬───┐    ┌───┬───┐    ┌───┬──────┐
│ 1 │ ●─┼──► │ 2 │ ●─┼──► │ 3 │ NULL │      se saca por front, se agrega por back
└───┴───┘    └───┴───┘    └───┴──────┘
```

Con sólo `front`, encolar tendría que recorrer hasta el final: O(n). Con `back` es O(1). El caso delicado: al sacar el último nodo, `back` también tiene que pasar a `NULL`. Si no, queda apuntando a un nodo liberado.

### 6. Costos

| Operación | Arreglo | Lista enlazada |
|---|---|---|
| Acceder al elemento `i` | O(1) | O(i) |
| Agregar o sacar al principio | O(n) (hay que correr todo) | O(1) |
| Agregar al final | O(1) amortizado | O(n), u O(1) con puntero al último |
| Sacar un nodo que ya tenés ubicado | O(n) | O(1) |
| Memoria por elemento | Sólo el valor | Valor + puntero + lo que agrega `malloc` |

### 7. Comparación

- En Rust, `struct Node { value: i32, next: Option<Box<Node>> }`. `Box` es dueño del siguiente nodo: liberar la cabeza libera toda la lista, y no hay forma de que dos nodos apunten al mismo.
- En Haskell, la lista `[a]` es exactamente una lista enlazada inmutable: `x : xs` es un nodo nuevo que apunta a `xs`, sin copiarla.

## Errores típicos

| Escribís | Pasa | Corrección |
|---|---|---|
| `free(node); node = node->next;` | Lee memoria liberada | Guardá `next` antes |
| `void push(Node *head, int v)` | Cambia la copia de `head` | `Node **` o un struct con el principio |
| Avanzar `head` para recorrer | Se pierde el principio de la lista | Variable auxiliar |
| No tratar la lista vacía en `append` | `NULL->next`: el programa se cae | Caso aparte, o el `Node **` |
| Al desencolar el último, no limpiar `back` | `back` queda colgando | `if (front == NULL) back = NULL;` |
| Eliminar y avanzar en el mismo paso | Se saltea el nodo siguiente | Avanzar sólo si no se eliminó |
| Usar -1 como "vacía" | No se distingue de un dato -1 | Devolver `bool` y el dato por puntero |

## Preguntas de teoría

**1.** (Clase C-01) ¿Por qué `Stack` es `struct Node **` y no `struct Node *`?

<details><summary>Respuesta</summary>

Porque `push` y `pop` cambian **cuál es el primer nodo**, y ese dato es una variable de quien llama. Con `struct Node *` la función recibiría una copia del puntero al tope: podría modificar los nodos, pero no hacer que quien llama vea un tope distinto. Con `struct Node **` recibe la dirección de esa variable y puede escribir en ella (`*stack = node`).
</details>

**2.** La versión de `pop` de la clase empieza con `struct Node *node = *stack; int value = node->value;`. ¿Qué pasa si la pila está vacía? ¿Cómo lo resolverías?

<details><summary>Respuesta</summary>

`node` es `NULL` y `node->value` desreferencia `NULL`: comportamiento indefinido, en la práctica `SIGSEGV`. Hay que preguntar antes. Como cualquier `int` puede ser un dato válido, conviene devolver `bool` (si había algo) y escribir el valor en un parámetro de salida: `bool stack_pop(Stack s, int *out)`.
</details>

**3.** La Guía 2 pide que `dequeue` devuelva -1 si la cola está vacía. ¿Qué problema tiene?

<details><summary>Respuesta</summary>

Si se encola un -1, al desencolarlo no se puede distinguir de "estaba vacía". Un valor centinela sólo sirve si nunca puede ser un dato. Las alternativas: devolver `bool` y el dato por puntero (`queue_try_dequeue`), o preguntar antes con `is_empty`. En Rust se devolvería `Option<i32>` y en Haskell `Maybe Int`.
</details>

**4.** ¿Qué diferencia hay entre ordenar intercambiando valores y ordenar enganchando nodos? ¿Cuándo importa?

<details><summary>Respuesta</summary>

Intercambiar valores es más simple pero copia los datos. Si el nodo tuviera un struct grande, sería caro. Además, si alguien guardaba un puntero a un nodo para encontrar "el dato X", después de ordenar ese nodo tiene otro dato. Enganchar nodos no copia datos y los punteros externos siguen apuntando al mismo dato, que sólo cambió de posición.
</details>

**5.** ¿Qué ventaja tiene recorrer con un `Node **` para eliminar?

<details><summary>Respuesta</summary>

El nodo a eliminar siempre está apuntado por "algún puntero": `head` si es el primero, o el `next` del anterior. Con `Node **link` se recorre ese puntero, y eliminar es `*link = (*link)->next` en todos los casos. Sin él, hay que tratar el primer nodo aparte y llevar un puntero al anterior.
</details>

**6.** ¿Cuánta memoria usa una lista de 1000 enteros comparada con un arreglo?

<details><summary>Respuesta</summary>

El arreglo usa 4000 bytes. Cada nodo tiene 4 bytes de valor, 4 de relleno y 8 de puntero (16 bytes), más lo que `malloc` agrega para llevar la cuenta de cada bloque (típicamente 16 más). Son unos 32 KB, ocho veces más. Además, los nodos quedan dispersos en memoria y recorrerlos aprovecha peor la caché.
</details>

## Ejercicios

Consignas completas en [`exercises.c`](exercises.c). Los tipos están en [`exercises.h`](exercises.h).

| # | Nivel | Ejercicio | Practicás |
|---|---|---|---|
| 1 | ★ | `stack_create`, `stack_push`, `stack_pop`, `stack_delete` | La pila de la clase, con `Node **` |
| 2 | ★ | `list_init`, `list_prepend`, `list_len`, `list_find` | Recorrer, insertar al principio |
| 3 | ★★ | `list_append`, `list_print`, `list_free` | Llegar al final, liberar sin leer memoria liberada |
| 4 | ★★ | `list_delete` | Eliminar en cualquier posición |
| 5 | ★★ | `queue_*` | Dos punteros, O(1), el problema del centinela |
| 6 | ★★ | `list_selection_sort`, `list_bubble_sort` | Ordenar intercambiando valores |
| 7 | ★★★ | `list_insertion_sort` | Ordenar enganchando nodos, orden estable |
| 8 | ★★★ | `list_reverse`, `list_remove_all` | Invertir los `next`, eliminar con `Node **` |
| 9 | ★★★ | `list_merge_sorted` | Mezclar enganchando nodos de dos listas |

## Cómo correr

```powershell
cd C:\Projects\leng-prog\c
.\test.ps1 07-linked-structures
.\test.ps1 07-linked-structures ej5
.\test.ps1 07-linked-structures -Solutions
```

## Para defender en un examen

- Cada nodo vive en el heap y lo une un puntero. Quien saca un nodo lo libera.
- Para cambiar el principio desde una función hace falta su dirección: `Node **` o un struct que lo contenga.
- Al liberar, se guarda el siguiente antes del `free`.
- Cola: puntero al primero y al último, y el último vuelve a `NULL` cuando se vacía.
- Un centinela (-1) confunde datos con errores: es mejor devolver `bool` y el dato por puntero, como `Option` en Rust.
