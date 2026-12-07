# 01 · Fundamentos

> Clase [C-01](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/C-01.md) · [Guía 1](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/guide-1.md) (primera parte) · [Instalar C](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/install-c.md)

C es chico: tipos primitivos, arreglos, structs, punteros y funciones. No hay clases, ni excepciones, ni recolector de basura. Este tema cubre lo que se parece a Java. Los temas siguientes cubren lo que no se parece.

## Qué tenés que dominar

- Compilar un programa, leer los *warnings* y entender por qué conviene `-Wall -Wextra`.
- Los tipos enteros y de punto flotante, y qué pasa al mezclarlos en una cuenta.
- `if`, `while`, `do … while`, `for` y `switch` (con su `break`).
- Prototipos: por qué el orden de las funciones importa en C.
- `#define` para no escribir números mágicos.
- `printf`/`fprintf` y `scanf`/`fscanf`, con sus formatos.

## Teoría

### 1. Compilar y ejecutar

```c
#include <stdio.h>

int main(void) {
    printf("Hello, world!\n");
    return 0;              /* 0 le dice al sistema operativo que todo salió bien */
}
```

```bash
gcc -std=c11 -Wall -Wextra -g hello.c -o hello
./hello
```

- `#include` copia el contenido de un archivo de cabecera (`.h`) antes de compilar. `stdio.h` declara `printf`.
- `-std=c11` fija la versión del lenguaje. `-Wall -Wextra` activan los avisos: en C muchos errores **compilan** igual, y el aviso es la única pista.
- `-g` agrega información para depurar (y para que los reportes de errores muestren líneas).
- En este repositorio no hace falta escribir el comando: `.\test.ps1 01-basics` compila tu código junto con las pruebas (ver [el índice de C](../README.md)).

### 2. Tipos

| Tipo | Tamaño típico | Formato en `printf` | Ejemplo |
|---|---|---|---|
| `char` | 1 byte | `%c` (carácter), `%d` (número) | `'A'` vale 65 |
| `int` | 4 bytes | `%d` | `-42` |
| `long long` | 8 bytes | `%lld` | `5000050000LL` |
| `unsigned int` | 4 bytes | `%u` | `4000000000u` |
| `size_t` | 8 bytes | `%zu` | lo que devuelven `sizeof` y `strlen` |
| `float` / `double` | 4 / 8 bytes | `%f` (`%.1f`: un decimal) | `3.5` |
| `bool` | 1 byte | `%d` | `true` (con `#include <stdbool.h>`) |

- El estándar sólo garantiza **mínimos**: `int` tiene al menos 16 bits. `sizeof(int)` dice cuánto mide en tu máquina.
- `char` es un número chico. `'A' + 1 == 'B'` y `'7' - '0' == 7`.
- No hay `boolean` como en Java: cualquier número distinto de 0 es verdadero. `stdbool.h` agrega `bool`, `true` y `false`.

### 3. Cuentas: el tipo lo decide todo

```c
int a = 7 / 2;          /* 3: división entera, se descartan los decimales */
int b = -7 / 2;         /* -3: trunca hacia el cero */
int c = -7 % 2;         /* -1: el resto tiene el signo del dividendo */
double d = 7 / 2;       /* 3.0: la división ya era entera antes de asignar */
double e = 7.0 / 2;     /* 3.5: alcanza con que uno sea double */
double f = (double)7 / 2;  /* 3.5: cast explícito */
```

- Si un operando es `double`, el otro se convierte a `double`. Si los dos son enteros, la cuenta es entera.
- **Overflow**: con `unsigned` el resultado da la vuelta (módulo 2ⁿ). Con enteros **con signo** es *comportamiento indefinido*: el programa puede hacer cualquier cosa. Por eso `factorial(21)` en un `long long` está mal aunque "devuelva algo".

### 4. Control de flujo

```c
for (int i = 0; i < n; i++) { ... }        /* como en Java */

while (n > 1) { ... }                       /* evalúa antes */

do { ... } while (respuesta != 0);          /* se ejecuta al menos una vez */

switch (mes) {
case 4: case 6: case 9: case 11:            /* varios case juntos */
    dias = 30;
    break;                                  /* sin break, sigue en el próximo case */
case 2:
    dias = 28;
    break;
default:
    dias = 31;
}
```

`goto etiqueta;` salta a `etiqueta:` dentro de la misma función. Existe, la Guía 1 lo pide en un ejercicio, y casi nunca conviene usarlo. Se practica en el [tema 02](../02-arrays-strings/README.md).

### 5. Funciones y prototipos

C compila de arriba hacia abajo. Para llamar a una función definida más abajo (o en otro archivo), hace falta su **prototipo**:

```c
int add(int a, int b);          /* prototipo: nombre, parámetros y retorno */

int main(void) {
    printf("%d\n", add(5, 3));
}

int add(int a, int b) {         /* definición */
    return a + b;
}
```

- Los `.h` (como `exercises.h` de cada tema) son listas de prototipos que se incluyen donde se usan.
- **En C todo se pasa por valor**: la función recibe una copia. Para que una función modifique una variable de quien llama hace falta un puntero ([tema 04](../04-pointers/README.md)).
- `int f(void)` declara que no recibe parámetros. `int f()` en C11 significa "parámetros sin especificar".

### 6. `#define` y `const`

```c
#define TABLE_MAX 300           /* el preprocesador reemplaza el texto antes de compilar */
const double PI = 3.14159;      /* una variable que no se puede modificar */
```

`#define` no tiene tipo ni ocupa memoria: es un reemplazo de texto. Por eso no lleva `=` ni `;`. Los "números mágicos" (un `300` suelto en el código) se reemplazan por un nombre que explica qué son.

### 7. Entrada y salida

```c
int n;
printf("Ingrese un número: ");
if (scanf("%d", &n) == 1)          /* & : scanf necesita la dirección de n */
    printf("%d es %s\n", n, n % 2 == 0 ? "par" : "impar");
```

- `scanf` devuelve cuántos valores pudo leer: 1 si leyó el entero, 0 si encontró otra cosa y `EOF` si se terminó la entrada. Hay que revisarlo.
- `fprintf(archivo, ...)` y `fscanf(archivo, ...)` son lo mismo, pero con un `FILE *`. `stdout` y `stdin` son la consola. Los ejercicios reciben un `FILE *` para que las pruebas puedan usar un archivo en lugar de la consola. El [tema 03](../03-files-io/README.md) trata archivos en detalle.

## Errores típicos

| Escribís | Pasa | Corrección |
|---|---|---|
| `9 / 5 * c` | Vale `1 * c`: división entera | `c * 9 / 5` o `9.0 / 5 * c` |
| `n % 2 == 1` para impar | Falla con negativos: `-3 % 2 == -1` | `n % 2 != 0` |
| `scanf("%d", n)` | `scanf` escribe en una dirección basura | `scanf("%d", &n)` |
| Olvidar el `break` en un `case` | Sigue ejecutando el `case` siguiente | Un `break` por `case`, salvo que agrupes a propósito |
| `if (x = 0)` | Asigna 0 y la condición es falsa | `if (x == 0)`. `-Wall` lo avisa |
| `int` para sumas grandes | Overflow: comportamiento indefinido | `long long` y `%lld` |
| `printf("%d", 3.5)` | El formato no coincide con el tipo: basura | `%f` para `double`. `-Wall` lo avisa |

## Preguntas de teoría

**1.** ¿Qué imprime `printf("%d %d %f\n", 7 / 2, -7 % 3, 7 / 2.0);`?

<details><summary>Respuesta</summary>

`3 -1 3.500000`. `7 / 2` es división entera. `-7 % 3` es -1 porque la división trunca hacia el cero (-7 = 3 · (-2) - 1). `7 / 2.0` es `double` y `%f` imprime seis decimales.
</details>

**2.** ¿Por qué C necesita prototipos y Java no?

<details><summary>Respuesta</summary>

El compilador de C lee el archivo de arriba hacia abajo, en una sola pasada, y cada archivo `.c` se compila por separado. Para verificar una llamada necesita conocer de antemano el tipo de la función. Java compila todas las clases juntas y conoce todos los métodos antes de verificar las llamadas.
</details>

**3.** ¿Qué diferencia hay entre `#define MAX 300` y `const int MAX = 300;`?

<details><summary>Respuesta</summary>

`#define` es un reemplazo de texto que hace el preprocesador: no tiene tipo, no ocupa memoria y no respeta los bloques. `const int` es una variable de verdad, con tipo y dirección, que el compilador no deja modificar. En C (a diferencia de C++), una `const int` no sirve como tamaño de un arreglo global, por eso se sigue usando `#define` para eso.
</details>

**4.** `factorial(21)` en un `long long` devuelve un número negativo. ¿Es un error del programa o del lenguaje?

<details><summary>Respuesta</summary>

Del programa. 21! no entra en 64 bits con signo, y el overflow de enteros con signo es *comportamiento indefinido*: el estándar no dice qué pasa. En la práctica suele dar la vuelta y quedar negativo, pero el compilador puede optimizar suponiendo que nunca ocurre. Hay que validar el rango (`n <= 20`) o usar otra representación.
</details>

**5.** ¿Por qué `scanf("%d", &n)` lleva `&` y `printf("%d", n)` no?

<details><summary>Respuesta</summary>

En C los argumentos se pasan por valor. `printf` sólo necesita leer el valor de `n`. `scanf` tiene que **escribir** en `n`, así que necesita su dirección (`&n`). Es el primer contacto con punteros: se ve en el [tema 04](../04-pointers/README.md).
</details>

**6.** ¿Qué hace este `switch` con `mes = 4`?

```c
switch (mes) {
case 4: dias = 30;
case 2: dias = 28;
default: dias = 31;
}
```

<details><summary>Respuesta</summary>

Deja `dias = 31`. Sin `break`, después de `case 4` la ejecución sigue en `case 2` y en `default` (*fall through*). Hay que cerrar cada caso con `break`.
</details>

## Ejercicios

Consignas completas en [`exercises.c`](exercises.c).

| # | Nivel | Ejercicio | Practicás |
|---|---|---|---|
| 1 | ★ | `celsius_to_fahrenheit`, `fahrenheit_to_celsius` | Cuentas con `double`, división entera |
| 2 | ★ | `is_even`, `is_odd`, `sum_to_for`, `sum_to_while` | `%` con negativos, `for` y `while` |
| 3 | ★ | `factorial` | `while`, límites de `long long` |
| 4 | ★★ | `fibonacci` | Dos variables que avanzan juntas, overflow |
| 5 | ★★ | `celsius_table` | `#define`, `fprintf` con formato |
| 6 | ★★ | `parity_report` | `fscanf` y su valor de retorno |
| 7 | ★★ | `is_leap_year`, `days_in_month` | Condiciones compuestas, `switch` |
| 8 | ★★ | `gcd`, `is_prime` | Algoritmo de Euclides, evitar overflow en la condición |
| 9 | ★★★ | `binomial` | Orden de las operaciones para no desbordar |
| 10 | ★★★ | `collatz_steps`, `longest_collatz` | Combinar funciones, `long long` |

## Cómo correr

```powershell
cd C:\Projects\leng-prog\c
.\test.ps1 01-basics                  # tus soluciones
.\test.ps1 01-basics ej4              # sólo el ejercicio 4
.\test.ps1 01-basics -Solutions       # la referencia
```

## Para defender en un examen

- C compila a código de máquina y no revisa nada en ejecución: el tipo de cada expresión lo decide el compilador, y los errores de rango no avisan.
- La división entre enteros es entera. El overflow con signo es comportamiento indefinido.
- Todo se pasa por valor. Por eso `scanf` necesita `&`.
- `#define` es reemplazo de texto previo a la compilación. Los prototipos existen porque el compilador lee en una pasada.
