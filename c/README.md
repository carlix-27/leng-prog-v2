# C · Temas, ejercicios y exámenes

Un tema por carpeta, de lo más básico a la aritmética de punteros. Cada tema trae:

- `README.md`: la teoría, una tabla de errores típicos y preguntas de examen con respuesta desplegable.
- `exercises.c`: las consignas, con firmas y `TODO();`. **Acá escribís vos.**
- `exercises.h`: las declaraciones y los tipos del tema. No hace falta tocarlo.
- `solutions/exercises.c`: una solución de referencia comentada.
- `tests.c`: las pruebas, agrupadas por ejercicio (`ej1`, `ej2`…).

Los ejercicios van de ★ (aplicar la idea) a ★★★ (combinarla con otras o con casos borde).

## Temas

| # | Tema | Material de la cátedra |
|---|---|---|
| 01 | [Fundamentos: tipos, control de flujo, funciones](01-basics/README.md) | C-01, Guía 1 |
| 02 | [Arreglos y cadenas](02-arrays-strings/README.md) | C-01, Guía 1 |
| 03 | [Archivos y entrada/salida](03-files-io/README.md) | Guía 1 |
| 04 | [Punteros](04-pointers/README.md) | C-01, Memory-Managment |
| 05 | [Structs, `typedef`, `enum` y `union`](05-structs/README.md) | C-01, C-02, Guía 1 |
| 06 | [Memoria dinámica: `malloc`, `realloc`, `free`](06-dynamic-memory/README.md) | C-01, C-02, Memory-Managment, Guías 1 y 2 |
| 07 | [Pila, lista enlazada y cola](07-linked-structures/README.md) | C-01, C-02, Guía 2 |
| 08 | [Errores de memoria (y la Guía 3 resuelta)](08-memory-errors/README.md) | Guía 3, C-01, Memory-Managment |
| 09 | [Aritmética de punteros](09-pointer-arithmetic/README.md) | C-01, C-02, Guía 2 |
| ✎ | [Exámenes integradores](exams/README.md) | Todos |

El tema 08 es distinto: `exercises.c` no tiene `TODO()`, sino código con errores de memoria (como los de la Guía 3) que tenés que encontrar y corregir. Al principio sus pruebas fallan con el reporte de AddressSanitizer.

En el tema 09 la regla es no usar corchetes (`a[i]`): `test.sh` avisa si los encuentra.

## Cómo trabajar

Smart App Control de Windows bloquea los ejecutables que compilás vos, así que las pruebas corren en un contenedor Linux con gcc. Necesitás **Docker Desktop abierto**. La primera vez se descarga la imagen `gcc:14`, que tarda unos minutos.

```powershell
cd C:\Projects\leng-prog\c
.\test.ps1 04-pointers                  # todas las pruebas del tema, con tu código
.\test.ps1 04-pointers ej3              # sólo el ejercicio 3
.\test.ps1 04-pointers ej3 ej4          # los ejercicios 3 y 4
.\test.ps1 04-pointers -Solutions       # la solución de referencia
.\test.ps1 exams/1-agenda               # un examen
```

Si PowerShell no deja correr el script (*la ejecución de scripts está deshabilitada*), usá `powershell -ExecutionPolicy Bypass -File .\test.ps1 04-pointers` o, una sola vez, `Set-ExecutionPolicy -Scope CurrentUser RemoteSigned`.

Un orden recomendado para cada tema:

1. Leé la teoría del `README.md` y tapá las respuestas de las preguntas.
2. Resolvé los ejercicios en orden, corriendo las pruebas de cada uno.
3. Recién después compará con `solutions/exercises.c`. A veces hay más de una solución buena.
4. Respondé las preguntas en voz alta, como en un oral.

### Cómo leer el resultado

```
[OK]        ej1 swap  (4/4)
[FALLA]     ej2 increment_by, min_max  (8/10)
    - línea 32: max
        esperado: 8
        obtenido: 5
[PENDIENTE] ej3 divide  (falta resolver divide)
[ERROR]     ej4 sort3  (AddressSanitizer detectó un error de memoria: el reporte está arriba)

1/4 ejercicios completos (1 pendiente).
```

- **OK**: pasaron todas las comprobaciones del ejercicio (entre paréntesis, cuántas).
- **PENDIENTE**: alguna función del ejercicio todavía llama a `TODO();`.
- **FALLA**: el programa terminó bien, pero algún resultado no es el esperado. Para cada comprobación que falló se muestra la línea de `tests.c`, la expresión, lo esperado y lo obtenido. Abrí `tests.c` en esa línea para ver con qué datos se llamó a tu función.
- **MEMORIA**: los resultados están bien, pero quedaron bloques de `malloc` sin liberar.
- **ERROR**: el ejercicio se cortó. Puede ser un error de memoria (AddressSanitizer), un comportamiento indefinido (UBSan: overflow de enteros, desplazamientos inválidos…), un *segmentation fault* o más de 10 segundos de ejecución (¿un ciclo infinito?). El reporte del sanitizer aparece arriba de la línea: buscá la primera línea que mencione `exercises.c`. El [tema 08](08-memory-errors/README.md#4-cómo-leer-un-reporte-de-addresssanitizer) explica cómo leerlo.

Cada ejercicio corre en un proceso aparte: si uno se cuelga o rompe la memoria, los demás igual se prueban.

En los temas 06, 07, 08 y en los exámenes, las pruebas además simulan que `malloc` o `realloc` fallan, para ver que tu código lo maneje.

### Sin Docker

Si tenés gcc o clang en Linux, macOS o WSL, `test.sh` funciona directo:

```sh
cd leng-prog/c
./test.sh 04-pointers
./test.sh 04-pointers --solutions ej3
```

O a mano, para un tema:

```sh
gcc -std=c11 -Wall -Wextra -Wno-unused-parameter -g -fsanitize=address,undefined \
    -Itestkit -include testkit/alloc_hooks.h \
    04-pointers/tests.c 04-pointers/exercises.c -o build/04-pointers -lm
./build/04-pointers
```

Los binarios quedan en `build/`, que no se sube al repositorio.

## Para qué sirve cada carpeta

```
c/
├── 01-basics … 09-pointer-arithmetic   Los temas
├── exams/                               2 parciales simulados
├── testkit/                             Mini framework de pruebas (testkit.h)
├── test.ps1                             Corre test.sh en Docker (Windows)
├── test.sh                              Compila y corre las pruebas de un tema
└── build/                               Binarios generados (ignorado por git)
```

## C frente a Rust y Haskell

Varios temas cierran con una comparación, porque la mayoría de las preguntas de examen salen de ahí:

| En C… | En Rust… | En Haskell… |
|---|---|---|
| `malloc`/`free` a mano | *Ownership*: se libera al salir del alcance | Recolector de basura |
| `NULL` y códigos de error (`-1`, `false`) | `Option<T>` y `Result<T, E>` | `Maybe a` y `Either e a` |
| Un puntero colgando compila | El *borrow checker* lo rechaza | No hay punteros mutables |
| `void *` + tamaño + puntero a función | Genéricos y traits (`T: Ord`) | Polimorfismo paramétrico y clases de tipos |
| Desbordar un arreglo es comportamiento indefinido | Pánico con verificación de rango | Listas sin índices o `!!` con error |
| `union` + `enum` a mano | `enum` con datos | Tipos algebraicos (`data`) |
