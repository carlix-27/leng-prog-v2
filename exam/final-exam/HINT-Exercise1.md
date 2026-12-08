# HINT: Ejercicio 1 (dirección inicial y dirección resultante)

> Esto es una pista, no la resolución. Los ejemplos usan **`double`** y **`short`** a propósito,
> para que tú hagas las cuentas con `int` y `char` en `Exercise1.c`.

---

## 0. La consigna, desarmada

> *"Mostrá la **dirección inicial** y la **dirección resultante de sumar 1** a un puntero a cada arreglo."*

| Frase de la consigna | Qué significa | Forma general en C |
|---|---|---|
| dirección inicial | dónde **empieza** el arreglo en memoria (la dirección de su primer elemento) | `p` |
| dirección resultante de sumar 1 | a dónde apunta el puntero **después de avanzar una posición** | `p + 1` |

Te piden **dos direcciones por arreglo** (cuatro en total) y que las compares.

---

## 1. "Dirección inicial"

Un arreglo ocupa bytes **contiguos** en memoria. Su *dirección inicial* es la del primer byte,
que coincide con la dirección del elemento `[0]`.

En tu código, línea 5:

```c
int* p1 = list; // Puntero al primer elemento de list
```

Aquí `list` "decae" a un puntero a su primer elemento, así que **`p1` ya guarda la dirección inicial**.
Estas tres expresiones dan el mismo valor:

```c
list        // el arreglo, que decae a &list[0]
&list[0]    // dirección del primer elemento
p1          // el puntero que inicializaste con list
```

### Confusiones típicas

| Expresión | ¿Es la dirección inicial del arreglo? | Qué es realmente |
|---|---|---|
| `p1` | ✅ sí | la dirección guardada en el puntero |
| `*p1` | ❌ no | el **valor** del primer elemento, no una dirección |
| `&p1` | ❌ no | dónde está guardada **la variable puntero misma** (otra zona de memoria) |

`&p1` es la trampa más común: el puntero es una variable más y vive en su propia dirección, distinta de la del arreglo al que apunta.

---

## 2. "Dirección resultante" (aritmética de punteros)

La idea clave: **`p + 1` no suma 1 byte, avanza 1 elemento.**

```
dirección resultante = dirección inicial + 1 × sizeof(tipo apuntado)
```

El compilador sabe cuánto saltar porque conoce el tipo al que apunta el puntero (`*p`).

### Ejemplo con `double` (supongamos que ocupa 8 bytes)

```c
double d[2] = {1.5, 2.5};
double *pd = d;
```

Si `d` empezara en la dirección hipotética `0x1000`:

```
dirección   0x1000                       0x1008                       0x1010
            ├───────── d[0] (8 bytes) ───┼───────── d[1] (8 bytes) ───┤
            ▲                            ▲
            pd                           pd + 1
            (dirección inicial)          (dirección resultante)
```

- `pd`     → `0x1000`
- `pd + 1` → `0x1000 + 1 × 8` = `0x1008`

### Mismo razonamiento con `short` (supongamos que ocupa 2 bytes)

```c
short s[2] = {10, 20};
short *ps = s;
```

Si `s` empezara en `0x2000`:

- `ps`     → `0x2000`
- `ps + 1` → `0x2000 + 1 × 2` = `0x2002`

**Fíjate:** los dos punteros "suman 1", pero uno salta 8 bytes y el otro 2.
La **diferencia** entre la dirección resultante y la inicial siempre coincide con `sizeof` del tipo apuntado.
Esa comparación es lo que el ejercicio quiere que observes.

### Detalles que conviene tener claros

- `p + 1` **no modifica** `p`: solo calcula otra dirección. `p++` sí modifica `p`.
  Para mostrar las dos direcciones, te conviene no tocar el puntero original.
- `(pd + 1) - pd` vale `1`, no `8`: restar punteros da **elementos**, no bytes.
  Para ver la diferencia en bytes tienes que mirar los valores impresos (o convertir ambos a `char *` antes de restar).
- `*(pd + 1)` es el **valor** `2.5`, no una dirección. `pd + 1` (sin `*`) es la dirección.

### Ojo con la frase "puntero a cada arreglo"

Lo habitual (y lo que hiciste) es un puntero **al primer elemento** (`double *pd = d;`).
Existe también el puntero **al arreglo completo**, con otro tipo:

```c
double (*pa)[2] = &d;   // pa apunta al arreglo entero de 2 doubles
```

`pa` y `pd` tienen el **mismo valor numérico** (la dirección inicial), pero `pa + 1` salta
`sizeof(double[2])` = 16 bytes, o sea, pasa por encima de todo el arreglo.
No hace falta que lo uses, pero sirve para justificar por qué elegiste `int*` / `char*`.

---

## 3. Cómo se imprime una dirección (fragmento con `double`)

```c
printf("pd     = %p\n", (void *)pd);
printf("pd + 1 = %p\n", (void *)(pd + 1));
```

- `%p` es el especificador para direcciones.
- El cast a `(void *)` es lo que pide el estándar para `%p`.
- En Windows la salida suele verse como `000000000061FE10` (sin `0x`); en Linux, como `0x7ffd5c2a1b40`.
  Es la misma idea, solo cambia el formato.

---

## 4. Plantilla para tu caso (complétala tú)

Elige una dirección base hipotética para cada arreglo (como `0x1000` arriba) y aplica la fórmula
con los tamaños que fija la consigna (int de 4 bytes, punteros de 8 bytes).

| Arreglo | Puntero | Dirección inicial (hipotética) | Dirección resultante (`+ 1`) | Diferencia en bytes |
|---|---|---|---|---|
| `list`  (`int[2]`)  | `p1` | `0x____` | `0x____` | `?` |
| `clist` (`char[2]`) | `p2` | `0x____` | `0x____` | `?` |

Preguntas para guiarte (sin respuesta acá):

1. ¿Qué `sizeof` tiene que coincidir con la columna "Diferencia en bytes"?
2. ¿El tamaño **del puntero** (`sizeof(p1)` vs `sizeof(p2)`) depende del tipo al que apunta?
3. Si ejecutas el programa dos veces, ¿cambian las direcciones impresas? ¿Cambia la diferencia?
4. ¿Cuáles de estos números cambiarían en otra máquina o compilador?

---

## 5. Notas sobre tu `Exercise1.c` actual

- Falta `#include <stdio.h>` para poder usar `printf`.
- `void main()` con `return 0;` se contradice: una función `void` no devuelve valor.
  La forma estándar es `int main(void)` con `return 0;`.
- El comentario `// Direccion inicial` (línea 12) está fuera de `main`: los `printf` tienen que ir **dentro** de `main`.
- Tus arreglos y punteros son **globales**. Funciona igual, pero si los declaras dentro de `main`
  vivirán en el stack y las direcciones impresas se verán distintas. Es útil para la pregunta 4.
