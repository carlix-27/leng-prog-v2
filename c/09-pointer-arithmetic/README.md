# 09 · Aritmética de punteros

> Clases [C-01](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/C-01.md) y [C-02](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/C-02.md) (*Arrays, pointers and pointer arithmetic*) · [Guía 2](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/guide-2.md) (imprimir un array, longitud de una cadena e invertir en el lugar, sin `a[i]`)

En el tema 02 recorriste arreglos con índices. Acá se recorren moviendo punteros: `a[i]` es sólo una forma de escribir `*(a + i)`. Al final del tema, las mismas ideas sirven para escribir funciones que trabajan con **cualquier** tipo (`void *`), como `memcpy` y `qsort`.

**Regla de los ejercicios:** sin corchetes. `test.sh` avisa si encuentra `a[i]` en tu código.

## Qué tenés que dominar

- `p + i` avanza `i` **elementos**, no `i` bytes.
- La resta de punteros y para qué sirve.
- Rangos `[begin, end)` y el puntero "uno después del último".
- `*p++`, `(*p)++` y `*++p`: qué hace cada uno.
- Qué direcciones se pueden calcular y cuáles no.
- `void *`, `unsigned char *` y funciones genéricas con tamaño en bytes.
- Punteros a funciones, como el comparador de `qsort`.

## Teoría

### 1. `p + i` escala por el tamaño del tipo

```c
int a[5] = {10, 20, 30, 40};
int *ptr = a;          /* a decae a &a[0] */
*(ptr + 1) = 22;       /* a = {10, 22, 30, 40, 0} */
ptr += 2;              /* ahora apunta a a[2] */
*ptr += 14;            /* a = {10, 22, 44, 40, 0} */
```

Si `ptr` vale `0x1000` y `int` mide 4 bytes, `ptr + 1` vale `0x1004`. Con `char *` sería `0x1001` y con `double *`, `0x1008`. Por eso:

- `a[i]` es por definición `*(a + i)`. (Y como la suma conmuta, `i[a]` también compila. No lo uses.)
- `&a[i]` es `a + i`.

### 2. Restar y comparar

```c
const char *end = s;
while (*end != '\0') end++;
size_t length = end - s;      /* cantidad de elementos entre los dos */
```

- La resta de dos punteros **al mismo arreglo** da la distancia en elementos, como `ptrdiff_t`.
- `<`, `>`, `<=`, `>=` entre punteros sólo tienen sentido dentro del mismo arreglo. `==` y `!=` valen siempre.

### 3. Qué direcciones son válidas

Para un arreglo de `n` elementos:

| Dirección | Calcularla | Leerla o escribirla |
|---|---|---|
| `a` … `a + n - 1` | Sí | Sí |
| `a + n` (uno después del último) | Sí | **No** |
| `a - 1`, `a + n + 1` | **No**: comportamiento indefinido | No |

Por eso `reverse_in_place` con `n == 0` no puede calcular `a + n - 1`. Y por eso un rango se describe con `[begin, end)`: `end` es el "uno después del último", y el rango vacío es `begin == end`.

```c
for (const int *p = a; p < a + n; p++) sum += *p;     /* el recorrido típico */
```

### 4. `*p++` y compañía

| Expresión | Hace |
|---|---|
| `*p++` | Lee `*p` y después avanza `p` (el `++` es del puntero, posfijo) |
| `(*p)++` | Incrementa el valor apuntado, `p` no se mueve |
| `*++p` | Avanza `p` y lee el nuevo `*p` |
| `++*p` | Incrementa el valor apuntado y lo devuelve |

```c
while ((*d++ = *s++) != '\0') { }    /* strcpy clásico: copia hasta el '\0' inclusive */
```

### 5. Matrices en un arreglo plano

Una matriz de `rows × cols` se guarda fila por fila: el elemento `(i, j)` está en `m + i * cols + j`. Así es como C guarda `int m[3][4]`, y así se suele reservar una matriz con un solo `malloc`.

### 6. `void *` y bytes

`void *` es "una dirección de algo": acepta cualquier puntero sin cast, pero no se puede desreferenciar ni sumar, porque no tiene tamaño de elemento. Para trabajar byte por byte se convierte a `unsigned char *`, que puede leer la representación de cualquier objeto:

```c
void generic_swap(void *a, void *b, size_t size) {
    unsigned char *x = a, *y = b;
    while (size-- > 0) {
        unsigned char tmp = *x;
        *x++ = *y;
        *y++ = tmp;
    }
}
```

Con el tamaño en bytes, el elemento `i` de un arreglo genérico empieza en `(unsigned char *)base + i * size`. Así funcionan `memcpy`, `memmove`, `qsort` y `bsearch`.

### 7. `memcpy` contra `memmove`

```
memmove(s + 1, s, 4) sobre "abcdef":

hacia adelante:  a a c d e f → a a a d e f → a a a a e f → ...   (pisa lo que falta leer)
hacia atrás:     a b c d d f → a b c c d f → a b b c d f → a a b c d f   ✓
```

Si el destino está **después** del origen y se superponen, hay que copiar de atrás hacia adelante. `memcpy` no contempla la superposición (es más rápido). `memmove` sí.

### 8. Punteros a funciones

```c
int compare_ints(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);       /* evita el overflow de x - y */
}

int numbers[] = {5, 2, 9};
qsort(numbers, 3, sizeof *numbers, compare_ints);
```

`int (*compare)(const void *, const void *)` es un parámetro que guarda la dirección de una función. Es la forma de C de pasar comportamiento como argumento: lo mismo que un *closure* en Rust (`Fn`) o una función de orden superior en Haskell (`sortBy`), pero sin capturar variables y sin verificar los tipos de los datos (todo es `void *`).

## Errores típicos

| Escribís | Pasa | Corrección |
|---|---|---|
| `*p++` para incrementar el valor | Avanza el puntero | `(*p)++` |
| `p + i * sizeof(int)` | Avanza `i * 4` elementos, no `i` | `p + i` |
| `a + n - 1` con `n == 0` | Dirección inválida | Cortá antes: `if (n < 2) return;` |
| Leer `*end` en `[begin, end)` | Lee uno de más | `p != end` o `p < end` |
| `void *p; p + 1` | No compila en C estándar | `(unsigned char *)p + 1` |
| `memcpy` con regiones superpuestas | Comportamiento indefinido | `memmove` |
| Comparador `return x - y;` | Overflow con valores grandes | `(x > y) - (x < y)` |
| Avanzar el único puntero a un bloque de `malloc` | Se pierde el principio para el `free` | Recorré con una copia del puntero |

## Preguntas de teoría

**1.** (Clase C-01) ¿Qué imprime?

```c
int a[5] = {10, 20, 30, 40};
int *ptr = a;
*(ptr + 1) = 22;
ptr += 2;
*ptr += 14;
printf("{%d, %d, %d, %d, %d}\n", a[0], a[1], a[2], a[3], a[4]);
```

<details><summary>Respuesta</summary>

`{10, 22, 44, 40, 0}`. `ptr + 1` apunta a `a[1]`. Después de `ptr += 2`, `ptr` apunta a `a[2]` (30 + 14 = 44). `a[4]` vale 0 porque la inicialización parcial completa con ceros.
</details>

**2.** Si `int *p` vale `0x1000`, ¿cuánto valen `p + 3`, `(char *)p + 3` y `(double *)p + 3`?

<details><summary>Respuesta</summary>

Con `int` de 4 bytes y `double` de 8: `0x100C`, `0x1003` y `0x1018`. La aritmética multiplica por el tamaño del tipo **apuntado**.
</details>

**3.** ¿Qué hace `while ((*d++ = *s++) != '\0') {}`? ¿Por qué copia el terminador?

<details><summary>Respuesta</summary>

En cada vuelta copia `*s` en `*d` y avanza los dos punteros (los `++` posfijos se aplican después de usar el valor). El valor de la asignación es el carácter copiado: el ciclo termina **después** de copiar el `'\0'`, por eso el destino queda terminado.
</details>

**4.** ¿Por qué `str_length` puede devolver `end - s`? ¿Qué tipo tiene esa resta?

<details><summary>Respuesta</summary>

Porque `end` y `s` apuntan al mismo arreglo, y la resta de dos punteros al mismo arreglo es la cantidad de elementos entre ellos. Con `char *` cada elemento mide un byte, así que es la cantidad de caracteres. El tipo es `ptrdiff_t` (con signo), que se convierte a `size_t` porque `end >= s`.
</details>

**5.** ¿Por qué `qsort` recibe el tamaño de cada elemento y un comparador con `const void *`? ¿Qué pierde respecto de `sort` en Rust?

<details><summary>Respuesta</summary>

C no tiene genéricos: `qsort` no sabe qué tipo ordena. Con la dirección base, la cantidad y el tamaño puede ubicar cada elemento (`base + i * size`) y moverlo byte por byte. El comparador es lo único que entiende el tipo. Se pierde la verificación de tipos (pasar un comparador de `double` para un arreglo de `int` compila) y el rendimiento de no llamar por puntero a función en cada comparación. En Rust, `sort` es genérico: el compilador genera una versión por tipo y verifica que el tipo implemente `Ord`.
</details>

**6.** ¿Cuándo hace falta `memmove` en lugar de `memcpy`? Dá un ejemplo.

<details><summary>Respuesta</summary>

Cuando el origen y el destino se superponen. Por ejemplo, para insertar al principio de un arreglo hay que correr los elementos una posición a la derecha: `memmove(a + 1, a, (n - 1) * sizeof *a)`. Con `memcpy`, el resultado es indefinido (y AddressSanitizer lo reporta como `memcpy-param-overlap`).
</details>

## Ejercicios

Consignas completas en [`exercises.c`](exercises.c). Sin corchetes.

| # | Nivel | Ejercicio | Practicás |
|---|---|---|---|
| 1 | ★ | `print_array`, `str_length` | Recorrer con un puntero, resta de punteros (Guía 2) |
| 2 | ★ | `reverse_in_place` | Dos punteros que se acercan (Guía 2) |
| 3 | ★ | `sum_range`, `find_value` | Rangos `[begin, end)` |
| 4 | ★★ | `str_copy`, `str_find_char` | `*d++ = *s++`, el `'\0'` como dato |
| 5 | ★★ | `str_find` | Dos recorridos anidados con punteros |
| 6 | ★★ | `remove_value`, `trim` | Punteros de lectura y escritura, devolver un puntero adentro |
| 7 | ★★ | `matrix_trace`, `transpose` | Matrices en un arreglo plano |
| 8 | ★★★ | `my_memcpy`, `my_memmove` | `void *`, bytes, superposición |
| 9 | ★★★ | `generic_swap`, `generic_reverse` | Elementos de tamaño variable |
| 10 | ★★★ | `generic_insertion_sort` | Punteros a funciones, un `qsort` estable |
| 11 | ★★★ | `split_fields` | Partir en el lugar, arreglo de punteros dentro de un texto |
| 12 | ★★★ | `next_int`, `sum_ints` | Un cursor `const char **` que avanza |

## Cómo correr

```powershell
cd C:\Projects\leng-prog\c
.\test.ps1 09-pointer-arithmetic
.\test.ps1 09-pointer-arithmetic ej10
.\test.ps1 09-pointer-arithmetic -Solutions
```

## Para defender en un examen

- `p + i` avanza `i` elementos del tipo apuntado. `a[i]` es `*(a + i)`.
- La resta de punteros al mismo arreglo da la distancia en elementos.
- Se puede calcular "uno después del último", pero no leerlo. Nada antes del primero.
- `void *` + tamaño en bytes + puntero a función es la forma de C de escribir código genérico (`qsort`), sin verificación de tipos.
- `memmove` contempla la superposición. `memcpy`, no.
