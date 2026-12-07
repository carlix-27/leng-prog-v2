# 02 · Arreglos y cadenas

> Clase [C-01](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/C-01.md) · [Guía 1](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/guide-1.md) (rotar, `strcmp`, palíndromos, búsqueda binaria)

Un arreglo en C es un bloque de memoria con elementos del mismo tipo, uno al lado del otro. No guarda su longitud y nadie revisa los índices. Una cadena es un arreglo de `char` que termina en `'\0'`.

## Qué tenés que dominar

- Declarar e inicializar arreglos, y por qué una función necesita recibir `n`.
- Qué pasa al leer o escribir fuera del arreglo.
- La diferencia entre `strlen` y `sizeof`, y por qué existe el `'\0'`.
- La diferencia entre `char s[] = "hola"` y `char *s = "hola"`.
- Recorrer cadenas con índices, con uno o dos índices a la vez.

## Teoría

### 1. Arreglos

```c
int numbers[5] = {1, 2, 3, 4, 5};
int partial[5] = {1, 2};          /* {1, 2, 0, 0, 0}: lo que falta vale 0 */
int implicit[] = {10, 20, 30};    /* el compilador cuenta: 3 elementos */
int garbage[5];                   /* local sin inicializar: basura */

size_t count = sizeof numbers / sizeof numbers[0];    /* 5 */
```

- El tamaño se fija al declarar y no cambia. Para tamaños que se conocen en ejecución está `malloc` ([tema 06](../06-dynamic-memory/README.md)).
- **No hay control de límites**. `numbers[5] = 0;` compila y escribe en la memoria que sigue al arreglo. Es *comportamiento indefinido*: puede no pasar nada, romper otra variable o terminar el programa.
- Un arreglo no se puede asignar entero (`a = b;` no compila) ni comparar con `==`. Se copia elemento por elemento.

### 2. Arreglos como parámetros

```c
int sum(const int a[], int n) {   /* igual que: const int *a */
    /* sizeof a acá es el tamaño de un puntero (8), no del arreglo */
    int total = 0;
    for (int i = 0; i < n; i++) total += a[i];
    return total;
}

int values[] = {3, 4, 5};
sum(values, 3);
```

- Al pasar un arreglo a una función se pasa **la dirección del primer elemento**. Se dice que el arreglo *decae* a puntero. La función no copia los datos y no sabe cuántos son: por eso recibe `n`.
- Como recibe la dirección, la función **puede modificar** el arreglo de quien llama. `const` declara que no lo va a hacer, y el compilador lo hace cumplir.

### 3. Cadenas

```c
char text[] = "Hello";        /* 6 bytes: 'H' 'e' 'l' 'l' 'o' '\0' */
strlen(text);                 /* 5: caracteres antes del '\0' */
sizeof text;                  /* 6: bytes del arreglo, con el '\0' */
text[0] += 2;                 /* "Jello": el arreglo es nuestro, se puede modificar */

char *literal = "Hello";      /* puntero a un literal: memoria de sólo lectura */
literal[0] = 'J';             /* compila, pero es comportamiento indefinido */
```

- Todas las funciones de cadenas recorren hasta encontrar `'\0'`. Si falta el terminador, siguen leyendo memoria ajena.
- `char s[] = "..."` **copia** el literal a un arreglo propio, que se puede modificar. `char *s = "..."` **apunta** al literal, que vive en una zona de sólo lectura.
- `"a"` es una cadena de 2 bytes (`'a'`, `'\0'`). `'a'` es un `char` (el número 97).
- `a == b` con cadenas compara **direcciones**, no contenido. Para comparar el contenido se usa `strcmp(a, b) == 0`.

### 4. Los `char` son números

```c
char c = 'b';
c - 'a';             /* 1: posición en el alfabeto */
'7' - '0';           /* 7: dígito a número */
(char)('a' + 2);     /* 'c' */
```

`<ctype.h>` trae `isalpha`, `isdigit`, `isspace`, `toupper` y `tolower`. Reciben un `int` que tiene que ser un `unsigned char` o `EOF`, así que se llaman como `toupper((unsigned char)s[i])`. Un `char` con signo puede ser negativo (los bytes de `'á'` en UTF-8 lo son), y pasarlo así es comportamiento indefinido.

### 5. `<string.h>` en dos líneas

| Función | Hace | Cuidado |
|---|---|---|
| `strlen(s)` | Cuenta hasta el `'\0'` | O(n) cada vez: no la llames en la condición de un `for` sin necesidad |
| `strcpy(dst, src)` | Copia con el `'\0'` | No sabe cuánto mide `dst`: desborda si no entra |
| `strcmp(a, b)` | Negativo, 0 o positivo | El resultado no es siempre -1 o 1 |
| `strcat(dst, src)` | Agrega `src` al final de `dst` | Igual que `strcpy` |

En los ejercicios de este tema las escribís vos con índices. En el [tema 09](../09-pointer-arithmetic/README.md) las volvés a escribir con aritmética de punteros.

### 6. Dos índices

Muchos ejercicios de arreglos se resuelven con dos índices:

- **Que se acercan** (`i` desde el principio, `j` desde el final): invertir, palíndromos.
- **Lectura y escritura** (`read` adelante, `write` atrás): compactar o filtrar en el lugar sin otro arreglo. Funciona porque `write <= read`: nunca se pisa algo que todavía no se leyó.

## Errores típicos

| Escribís | Pasa | Corrección |
|---|---|---|
| `for (i = 0; i <= n; i++)` | Lee `a[n]`, que no existe | `i < n` |
| `sizeof a / sizeof a[0]` dentro de la función | `a` es un puntero: da 2 o 1 | Recibí `n` como parámetro |
| `char s[5] = "Hello";` | No queda lugar para el `'\0'` | `char s[6]` o `char s[]` |
| `if (s == "hola")` | Compara direcciones | `strcmp(s, "hola") == 0` |
| Modificar `char *s = "hola"` | Escribe en memoria de sólo lectura | `char s[] = "hola"` |
| Olvidar escribir el `'\0'` al armar una cadena | Se imprime basura hasta el próximo 0 | `s[len] = '\0'` al final |
| `toupper(s[i])` con un `char` negativo | Comportamiento indefinido | `toupper((unsigned char)s[i])` |

## Preguntas de teoría

**1.** (Clase C-01) ¿Qué imprime?

```c
char text[] = "Hello";
printf("%zu %zu\n", strlen(text), sizeof text);
```

<details><summary>Respuesta</summary>

`5 6`. `strlen` cuenta los caracteres antes del `'\0'`. `sizeof` mide el arreglo, que incluye el terminador. Si `text` fuera `char *text = "Hello"`, `sizeof text` daría el tamaño de un puntero (8 en 64 bits).
</details>

**2.** ¿Por qué `int f(int a[])` no puede calcular cuántos elementos recibió?

<details><summary>Respuesta</summary>

Porque recibe sólo la dirección del primer elemento: `int a[]` en un parámetro significa `int *a`. `sizeof a` da el tamaño del puntero. La longitud se pierde al pasar el arreglo, así que hay que pasarla aparte (o usar un centinela, como el `'\0'` de las cadenas).
</details>

**3.** ¿Qué puede pasar con este código? ¿Por qué el compilador no lo impide?

```c
int a[3] = {1, 2, 3};
int b = 10;
a[3] = 99;
```

<details><summary>Respuesta</summary>

`a[3]` está fuera del arreglo. Es comportamiento indefinido: puede pisar `b`, otra variable, la dirección de retorno de la función, o no notarse. C no guarda la longitud del arreglo en ejecución y no revisa índices, porque eso cuesta tiempo. Rust sí revisa (y entra en pánico) y Java lanza `ArrayIndexOutOfBoundsException`.
</details>

**4.** ¿Cuál de las dos líneas se puede modificar después con `s[0] = 'X'`? ¿Dónde vive cada una?

```c
char a[] = "hola";
char *b = "hola";
```

<details><summary>Respuesta</summary>

Sólo `a`. `a` es un arreglo de 5 `char` (en el stack si es local) inicializado con una copia del literal. `b` es un puntero (en el stack) al literal, que vive en la zona de datos de sólo lectura del programa. Escribir en `b[0]` es comportamiento indefinido: en Linux suele terminar con `SIGSEGV`.
</details>

**5.** (Guía 1) ¿Por qué búsqueda binaria es O(log n)? ¿Qué condición tiene que cumplir el arreglo?

<details><summary>Respuesta</summary>

En cada paso descarta la mitad de los elementos que quedan, así que con n elementos hacen falta a lo sumo ⌊log₂ n⌋ + 1 comparaciones. El arreglo tiene que estar ordenado: si no, descartar una mitad puede descartar el valor buscado.
</details>

**6.** ¿Por qué se suele escribir `low + (high - low) / 2` en lugar de `(low + high) / 2`?

<details><summary>Respuesta</summary>

Si `low` y `high` son grandes, `low + high` puede superar `INT_MAX`: overflow con signo, comportamiento indefinido. `high - low` nunca desborda porque los dos son índices válidos y `low <= high`.
</details>

## Ejercicios

Consignas completas en [`exercises.c`](exercises.c).

| # | Nivel | Ejercicio | Practicás |
|---|---|---|---|
| 1 | ★ | `array_max`, `array_min`, `array_average` | Recorrer con `n`, división con `double` |
| 2 | ★ | `rotate_right` | Correr elementos en el orden correcto |
| 3 | ★ | `my_strlen`, `my_strcmp` | El `'\0'` como fin, comparar como `unsigned char` |
| 4 | ★★ | `reverse_string`, `to_upper` | Dos índices que se acercan, `<ctype.h>` |
| 5 | ★★ | `is_palindrome` | Dos índices que se saltean espacios |
| 6 | ★★ | `letter_frequency`, `is_anagram` | `c - 'a'` como índice, reusar funciones |
| 7 | ★★ | `count_words` | Estado "dentro o fuera de una palabra" |
| 8 | ★★ | `binary_search`, `binary_search_goto` | Búsqueda binaria, `goto` |
| 9 | ★★★ | `compact_spaces` | Índice de lectura e índice de escritura |
| 10 | ★★★ | `merge_sorted`, `remove_duplicates` | Tres índices, filtrar en el lugar |

## Cómo correr

```powershell
cd C:\Projects\leng-prog\c
.\test.ps1 02-arrays-strings
.\test.ps1 02-arrays-strings ej9
.\test.ps1 02-arrays-strings -Solutions
```

## Para defender en un examen

- Un arreglo es memoria contigua sin longitud guardada. Al pasarlo a una función se pasa la dirección del primero.
- Ni el compilador ni el programa revisan los índices: salirse del arreglo es comportamiento indefinido, no una excepción.
- Una cadena es un arreglo de `char` terminado en `'\0'`. `strlen` cuenta, `sizeof` mide el arreglo.
- Un literal vive en memoria de sólo lectura. `char s[] = "..."` hace una copia modificable.
