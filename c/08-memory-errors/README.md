# 08 · Errores de memoria

> [Guía 3](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/guide-3/README.md) ([`main_no_hints.c`](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/guide-3/main_no_hints.c)) · Clase [C-01](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/C-01.md) (*Problems with Memory Handling in C*) · [Memory-Managment](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/Memory-Managment.md)

La Guía 3 pide explicar qué pasa en cada función `bad` y proponer una solución. Este tema la resuelve abajo y la convierte en práctica: en [`exercises.c`](exercises.c) cada función **ya está escrita y tiene uno de esos errores**. Tu trabajo es encontrarlo, nombrarlo y arreglarlo.

Es el tema que explica por qué existe Rust.

## Qué tenés que dominar

- Qué es el *comportamiento indefinido* y por qué "en mi máquina funciona" no prueba nada.
- Reconocer y nombrar cada error: desborde, uso después de liberar, doble liberación, free inválido, fuga, puntero colgante, variable sin inicializar, overflow en el tamaño.
- Leer un reporte de AddressSanitizer.
- Qué errores evita Rust al compilar, cuáles detecta en ejecución y cuáles siguen siendo posibles.

## Teoría

### 1. Comportamiento indefinido

Cuando un programa hace algo que el estándar declara *indefinido* (leer fuera de un arreglo, usar memoria liberada, overflow con signo), el estándar no exige nada: puede funcionar, dar un resultado raro, terminar con `SIGSEGV` o romper otra parte del programa mucho después. Puede comportarse distinto según el compilador, las opciones de optimización o el contenido de la memoria. Por eso estos errores son difíciles: el síntoma aparece lejos de la causa, o no aparece hasta que el programa está en producción.

### 2. Dos familias

| Familia | Error | Ejemplo |
|---|---|---|
| **Espacial**: acceder fuera de un bloque | Desborde de buffer (stack o heap) | `strcpy` a un arreglo chico, `i <= n` |
| | Cadena sin terminar | Pisar el `'\0'` |
| | Overflow en el tamaño | `n * sizeof(int)` da la vuelta y se reserva poco |
| **Temporal**: acceder fuera de la vida de un bloque | Uso después de liberar (*use after free*) | Leer `p` después de `free(p)` |
| | Doble liberación (*double free*) | `free(p)` dos veces, o dos alias |
| | Puntero colgante | Devolver `&local` |
| **Otros** | Fuga (*leak*) | Perder la única referencia a un bloque |
| | Free inválido | `free` de algo que no es el principio de un bloque de `malloc` |
| | Variable sin inicializar | `int x; if (x == 1)` |
| | Desborde del stack | Recursión demasiado profunda |

### 3. Herramientas

- **`-Wall -Wextra`**: el compilador avisa algunos casos (`return &local`, variables sin inicializar, formatos de `printf`).
- **AddressSanitizer** (`-fsanitize=address`): el compilador agrega verificaciones a cada acceso. Detecta desbordes, usos después de liberar, dobles liberaciones y free inválidos **en el momento en que ocurren**, con la línea exacta. `test.sh` lo activa siempre que el compilador lo permita.
- **UndefinedBehaviorSanitizer** (`-fsanitize=undefined`): overflow con signo, desreferencias de `NULL`, desplazamientos inválidos.
- **Valgrind** (Linux): no necesita recompilar, pero es mucho más lento.
- **El contador de las pruebas**: el kit cuenta los bloques reservados y avisa si quedó alguno sin liberar (`[MEMORIA]` o un `CHECK_NO_LEAKS` que falla).

### 4. Cómo leer un reporte de AddressSanitizer

Este es el reporte (acortado) de `filled` con el error original:

```
==27==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x502000000013 ...
WRITE of size 4 at 0x502000000013 thread T0
    #0 0x4057e0 in filled 08-memory-errors/exercises.c:49        ← dónde ocurrió
    #1 0x404a9e in ej2 08-memory-errors/tests.c:25               ← quién la llamó
0x502000000013 is located 0 bytes after 16-byte region [...)     ← justo después del bloque
allocated by thread T0 here:
    #1 0x4057a1 in filled 08-memory-errors/exercises.c:47        ← dónde se reservó
```

1. La primera línea dice **el tipo** de error.
2. `READ`/`WRITE of size N` dice si se leyó o se escribió, y cuántos bytes.
3. La primera línea de la pila (`#0`) que está en tu código dice **dónde**.
4. "located N bytes after/before" y "allocated here" / "freed here" dicen **qué bloque** y su historia.

El resto (la tabla de *shadow bytes*) no hace falta leerlo.

### 5. ¿Y Rust?

| Error de C | En Rust (sin `unsafe`) |
|---|---|
| Desborde de un arreglo | Se revisa el índice en ejecución: `panic`, no corrupción |
| Uso después de liberar, puntero colgante | No compila: el préstamo no puede vivir más que el dueño |
| Doble liberación | No compila: un solo dueño, que libera una sola vez |
| Free inválido | No existe `free` manual |
| Variable sin inicializar | No compila (E0381) |
| Overflow con signo | `panic` en modo debug; vuelta en release, sin comportamiento indefinido |
| Fuga | **Posible y segura**: `Box::leak`, ciclos de `Rc`. No rompe la memoria |
| Desborde del stack | Termina el programa de forma controlada |

## La Guía 3, resuelta

<details><summary>bad1 · strcpy de 16 bytes a un arreglo de 8</summary>

**Desborde de buffer en el stack.** `strcpy` copia los 16 `'A'` y el `'\0'` (17 bytes) en `buf[8]`, sin saber cuánto mide. Pisa lo que haya después en el stack: otras variables o la dirección de retorno (así funcionan muchos ataques). **Solución:** un buffer del tamaño necesario, o copiar con límite: `snprintf(buf, sizeof buf, "%s", s)`.
</details>

<details><summary>bad2 · for (i = 0; i <= 8; ++i) p[i] = 'A' con malloc(8)</summary>

**Desborde por uno en el heap.** Los índices válidos son 0 a 7. `p[8]` escribe un byte después del bloque, donde el allocator puede guardar datos de control: el error aparece después, en otro `malloc` o `free`. **Solución:** `i < 8`.
</details>

<details><summary>bad3 · s[3] = 'x' en char s[4] = "abc"</summary>

**Cadena sin terminar.** `s[3]` era el `'\0'`. `puts(s)` sigue leyendo después del arreglo hasta encontrar un 0 por casualidad: lectura fuera de límites, y se imprime basura. **Solución:** dejar lugar para el terminador (`char s[5]`) y escribir `s[4] = '\0'`.
</details>

<details><summary>bad4 · malloc(n * 2 * sizeof *a) con n = SIZE_MAX / 2 + 1</summary>

**Overflow en el cálculo del tamaño.** `n * 2` da la vuelta y vale 0, así que se pide `malloc(0)`. Puede devolver un puntero válido a un bloque de 0 bytes, y `a[0] = 1` escribe fuera de él. **Solución:** verificar antes de multiplicar (`if (n > SIZE_MAX / 2 / sizeof *a)`) o usar `calloc(n * 2, sizeof *a)` después de verificar `n * 2`.
</details>

<details><summary>bad5 · malloc(len) con int len = -5</summary>

**Tamaño negativo.** `malloc` recibe un `size_t` (sin signo): -5 se convierte en 2⁶⁴ − 5. La reserva falla y devuelve `NULL`. El código lo revisa, así que no se cae, pero el error de lógica es haber calculado un tamaño negativo. **Solución:** validar `len >= 0` antes de convertir.
</details>

<details><summary>bad6 · *p = 42 después de free(p)</summary>

**Uso después de liberar.** El bloque ya es del allocator, que puede habérselo dado a otro `malloc` o usarlo para su propia contabilidad. Escribir ahí corrompe datos ajenos. **Solución:** no usar el puntero después del `free`. Asignar `p = NULL` justo después ayuda: un uso posterior falla enseguida.
</details>

<details><summary>bad7 · free(p) dos veces</summary>

**Doble liberación.** El allocator registra el bloque como libre dos veces y su estructura interna queda corrupta. glibc suele detectarlo y abortar (`free(): double free detected`). **Solución:** liberar una vez y poner `p = NULL` (`free(NULL)` no hace nada).
</details>

<details><summary>bad8 · p = malloc(100); p = malloc(200)</summary>

**Fuga de memoria.** Se pierde la única referencia al bloque de 100 bytes, que queda reservado hasta que termine el programa. **Solución:** `free(p)` antes de reasignar, o `realloc`.
</details>

<details><summary>bad9 · free(p + 2)</summary>

**Free inválido.** `free` sólo acepta exactamente la dirección que devolvió `malloc`. Con otra dirección, el allocator lee datos de control que no existen: comportamiento indefinido (glibc suele abortar con `free(): invalid pointer`). Además, el bloque original no se libera. **Solución:** `free(p)`.
</details>

<details><summary>bad10 · devolver &x de una variable local</summary>

**Puntero colgante.** `x` vive en el stack de `returns_local_bad` y deja de existir al volver. La próxima llamada reutiliza esa memoria. GCC avisa (`-Wreturn-local-addr`) y hasta devuelve `NULL`. **Solución:** devolver el valor (`int`), reservar con `malloc` (y que quien llama libere), o que quien llama pase la dirección de su variable.
</details>

<details><summary>bad11 · if (x == 123) con int x sin inicializar</summary>

**Lectura de una variable sin inicializar.** Una local no empieza en 0: tiene lo que haya quedado en el stack. El resultado cambia entre ejecuciones y compilaciones, y para el estándar es comportamiento indefinido. **Solución:** inicializar siempre (`int x = 0;`). `-Wall` lo avisa en muchos casos.
</details>

<details><summary>bad12 · malloc(1 << 62) y p[0] = 'x' sin revisar</summary>

**Desreferencia de `NULL`.** Reservar 4 EB falla y `malloc` devuelve `NULL`. `p[0] = 'x'` escribe en la dirección 0: `SIGSEGV`. **Solución:** revisar siempre el resultado de `malloc`.
</details>

<details><summary>bad13 · p = realloc(p, SIZE_MAX / 4)</summary>

**`realloc` que pierde el original.** El `realloc` falla y devuelve `NULL`, pero el bloque de 10 bytes sigue reservado. Al asignar el resultado a `p` se pierde la única referencia: fuga (el código hace `return` sin liberarlo). **Solución:** `char *tmp = realloc(p, n); if (tmp == NULL) { free(p); return; } p = tmp;`.
</details>

<details><summary>bad14 · memcpy(buf + 2, buf, 8)</summary>

**`memcpy` con regiones superpuestas.** Origen y destino comparten 6 bytes. `memcpy` puede copiar en cualquier orden, y si copia hacia adelante pisa bytes del origen antes de leerlos. El resultado es indefinido. **Solución:** `memmove`, que contempla la superposición.
</details>

<details><summary>bad15 · sprintf de 21 caracteres en buf[16]</summary>

**Desborde con `sprintf`.** `"0123456789 ABCDEFGHIJ"` son 21 caracteres más el `'\0'`: 22 bytes en 16. **Solución:** `snprintf(buf, sizeof buf, "%s %s", a, b)`, que corta y devuelve cuánto habría hecho falta, o un buffer más grande.
</details>

<details><summary>bad16 · rec(1000000000)</summary>

**Desborde del stack.** Cada llamada ocupa un marco en el stack (dirección de retorno, parámetro, registros guardados), y el stack mide unos pocos MB. Mil millones de marcos no entran: `SIGSEGV`. Con `-O2`, GCC puede convertir esta recursión de cola en un ciclo y el programa no se cae, lo que muestra que el comportamiento depende del compilador. **Solución:** un ciclo.
</details>

<details><summary>bad18 · free(&local) y free(&static_x)</summary>

**Free de memoria que no es del heap.** `local` está en el stack y `static_x` en la zona de datos: ninguno vino de `malloc`. El allocator intenta leer sus datos de control y aborta, o corrompe el heap. **Solución:** sólo se libera lo que devolvieron `malloc`, `calloc` o `realloc`.
</details>

<details><summary>bad20 · alias[0] = 'x' después de free(p)</summary>

**Uso después de liberar a través de un alias.** `alias` y `p` apuntan al mismo bloque. Liberar por uno invalida los dos, aunque `alias` "no se haya tocado". Poner `p = NULL` no alcanza: `alias` sigue colgando. **Solución:** tener claro quién es el dueño del bloque y no usar ningún alias después de liberarlo. Es exactamente lo que Rust verifica con sus reglas de préstamo.
</details>

(En el archivo de la guía no hay `bad17` ni `bad19`.)

## Preguntas de teoría

**1.** Un programa con un *use after free* pasó todas las pruebas durante meses. ¿Cómo puede ser?

<details><summary>Respuesta</summary>

Después de `free`, los bytes suelen quedar como estaban hasta que el allocator reutilice el bloque. Si nadie reservó memoria en el medio, leerlos devuelve el valor viejo y "funciona". Basta con que cambie el orden de las reservas (otra entrada, otra versión de la biblioteca) para que el bloque se reutilice y el error aparezca.
</details>

**2.** ¿Por qué un desborde de buffer en el stack es un problema de seguridad y no sólo un error?

<details><summary>Respuesta</summary>

En el stack, cerca de los arreglos locales, está la dirección de retorno de la función. Si quien controla la entrada puede desbordar el arreglo, puede escribir una dirección de retorno elegida y hacer que el programa salte a código suyo. Es el ataque clásico de *stack smashing*. Las defensas (canarios, ASLR, stack no ejecutable) lo dificultan, pero el arreglo correcto es no desbordar.
</details>

**3.** ¿Qué diferencia hay entre una fuga y un *use after free*? ¿Cuál es peor?

<details><summary>Respuesta</summary>

Una fuga es memoria que se reservó y nunca se libera: el programa usa más memoria de la necesaria, pero sus datos siguen siendo correctos. Un *use after free* accede a memoria que ya no es suya: es comportamiento indefinido y puede corromper otros datos o ser explotado. Por eso Rust considera segura una fuga y prohíbe el *use after free*.
</details>

**4.** ¿Qué errores de la tabla del punto 2 evita Rust en compilación, cuáles detecta en ejecución y cuáles no evita?

<details><summary>Respuesta</summary>

En compilación: uso después de liberar, punteros colgantes, doble liberación, free inválido y variables sin inicializar (ownership, préstamos, lifetimes y la regla de inicialización). En ejecución: los índices fuera de rango (`panic`) y el overflow en debug. No evita: las fugas (`Box::leak`, ciclos de `Rc`, que son seguros) ni la recursión infinita.
</details>

## Ejercicios

En este tema el código ya está escrito y tiene un error. Encontralo, explicalo en un comentario y arreglalo sin cambiar la firma.

| # | Nivel | Función | Error de la guía |
|---|---|---|---|
| 1 | ★ | `copy_into` | bad1 |
| 2 | ★ | `duplicate`, `filled` | bad2 (y el `+ 1` del `'\0'`) |
| 3 | ★ | `make_initials` | bad3 |
| 4 | ★★ | `sum_then_release`, `pair_free` | bad6, bad7, bad20 |
| 5 | ★★ | `trim_left_copy` | bad9 |
| 6 | ★★ | `build_greeting` | bad8 |
| 7 | ★★ | `make_counter`, `count_positives` | bad10, bad11 |
| 8 | ★★★ | `push_char` | bad13 |
| 9 | ★★★ | `insert_prefix`, `format_pair` | bad14, bad15 |
| 10 | ★★★ | `alloc_table`, `alloc_text` | bad4, bad5, bad12 |
| 11 | ★★★ | `sum_to` | bad16 |

Un orden recomendado: leé la función, anotá en papel qué error creés que tiene, y recién después corré la prueba y compará con el reporte del sanitizer.

## Cómo correr

```powershell
cd C:\Projects\leng-prog\c
.\test.ps1 08-memory-errors
.\test.ps1 08-memory-errors ej4
.\test.ps1 08-memory-errors -Solutions
```

## Para defender en un examen

- C no verifica límites ni vidas de los bloques: los errores de memoria son comportamiento indefinido, no excepciones.
- Familias: espaciales (fuera del bloque) y temporales (fuera de la vida del bloque), más fugas y lecturas sin inicializar.
- Sanitizers y Valgrind los detectan en ejecución, sólo en los caminos que se prueban.
- Rust convierte los temporales en errores de compilación (ownership y préstamos) y los espaciales en `panic`. Las fugas siguen siendo posibles, pero no son inseguras.
