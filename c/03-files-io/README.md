# 03 · Archivos y entrada/salida

> [Guía 1](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/guide-1.md) (imprimir archivo, contar, compactar espacios, palabras por línea, histograma, estadísticas) · K&R, capítulo 7

La segunda mitad de la Guía 1 lee archivos de texto. En C un archivo abierto es un `FILE *`, y la consola también lo es: `stdin`, `stdout` y `stderr`. Por eso una función que recibe un `FILE *` sirve igual para un archivo o para el teclado y la pantalla.

## Qué tenés que dominar

- Abrir con `fopen`, revisar que no devuelva `NULL` y cerrar con `fclose`.
- Leer carácter por carácter con `fgetc` y por qué el resultado es `int`.
- Leer con formato con `fscanf` y revisar cuántos valores leyó.
- El patrón `while ((c = fgetc(in)) != EOF)` y por qué `while (!feof(f))` está mal.
- Las líneas como secuencias que terminan en `'\n'` (salvo, a veces, la última).

## Teoría

### 1. Abrir y cerrar

```c
FILE *file = fopen("datos.txt", "r");
if (file == NULL) {
    perror("datos.txt");      /* imprime el motivo: "No such file or directory" */
    return 1;
}
/* ... usar file ... */
fclose(file);
```

| Modo | Para | Si el archivo no existe | Si existe |
|---|---|---|---|
| `"r"` | Leer | Error (`NULL`) | Lee desde el principio |
| `"w"` | Escribir | Lo crea | **Lo vacía** |
| `"a"` | Agregar al final | Lo crea | Escribe al final |
| `"r+"`, `"w+"` | Leer y escribir | Como `r` / como `w` | Como `r` / como `w` |

- Agregar `b` (`"rb"`, `"wb"`) abre en modo binario. En Windows, el modo texto convierte `"\r\n"` en `'\n'` al leer y al revés al escribir. En Linux no hay diferencia.
- Cada `fopen` exitoso necesita su `fclose`: libera el recurso y **vacía el buffer**. Lo escrito con `fprintf` puede quedar en memoria hasta el `fclose` (o un `fflush`).

### 2. Carácter por carácter

```c
int c;                                  /* int, no char */
while ((c = fgetc(in)) != EOF) {
    if (c == '\n') lines++;
    fputc(c, out);
}
```

- `fgetc` devuelve el byte leído (0 a 255) **o** `EOF` (que vale -1). Son 257 valores posibles, y un `char` sólo tiene 256: si `c` fuera `char`, el byte 255 se confundiría con `EOF`, o (si `char` no tiene signo) el ciclo no terminaría nunca.
- El paréntesis en `(c = fgetc(in)) != EOF` importa: sin él, `c` recibiría el resultado de la comparación (0 o 1).

### 3. El error de `feof`

```c
while (!feof(in)) {          /* MAL */
    c = fgetc(in);
    procesar(c);             /* procesa EOF como si fuera un carácter */
}
```

`feof` no adivina el futuro: se vuelve verdadero **después** de que una lectura falla. El ciclo hace una vuelta de más con `c == EOF`. La forma correcta es preguntar por el resultado de la lectura, como en la sección 2.

### 4. Con formato

```c
int value, count = 0;
while (fscanf(in, "%d", &value) == 1) count++;
```

- `fscanf` devuelve cuántos valores asignó: 1 si leyó el número, 0 si encontró otra cosa (por ejemplo, una letra) y `EOF` si se terminó el archivo. Comparar con `== 1` cubre los dos casos de fin.
- `%d` saltea espacios, tabs y saltos de línea antes del número.
- Si `fscanf` devuelve 0, el carácter que no pudo leer **queda** en el archivo: volver a llamar con `%d` vuelve a fallar en el mismo lugar.

### 5. Por líneas

```c
char line[100];
while (fgets(line, sizeof line, in) != NULL) { ... }
```

`fgets` lee hasta el `'\n'` (incluido) o hasta llenar `sizeof line - 1` caracteres, y siempre termina con `'\0'`. Si la línea es más larga que el buffer, llega en varios pedazos. Por eso, cuando no se conoce el largo máximo, conviene procesar carácter por carácter.

### 6. Volver al principio

`rewind(f)` vuelve al principio de un archivo común. `ftell` dice la posición actual y `fseek` mueve la posición. No funcionan con la consola ni con una tubería (`stdin` redirigido desde otro programa).

### 7. La consola es un archivo

```bash
./programa < entrada.txt > salida.txt
```

Con `<` y `>`, la terminal conecta `stdin` y `stdout` a archivos sin que el programa se entere. Los mensajes de error van a `stderr` (`fprintf(stderr, ...)`), que no se redirige con `>`.

## Errores típicos

| Escribís | Pasa | Corrección |
|---|---|---|
| `char c = fgetc(in);` | No distingue el byte 255 de `EOF` | `int c` |
| `while (!feof(in))` | Una vuelta de más con `EOF` | `while ((c = fgetc(in)) != EOF)` |
| No revisar `fopen` | `fgetc(NULL)`: el programa se cae | `if (file == NULL)` |
| Olvidar `fclose` | Se pierde lo que quedó en el buffer, se agotan los archivos abiertos | Un `fclose` por cada `fopen` |
| `while (fscanf(in, "%d", &x))` | `EOF` es -1, que es verdadero: ciclo infinito | `== 1` |
| Contar líneas sólo con los `'\n'` | La última línea sin `'\n'` no cuenta | Recordar el último carácter |

## Preguntas de teoría

**1.** ¿Por qué `fgetc` devuelve `int`?

<details><summary>Respuesta</summary>

Porque tiene que poder devolver cualquiera de los 256 valores de un byte y además `EOF`. Con un `char` no hay lugar para el valor extra: si `char` tiene signo, el byte 255 vale -1 y se confunde con `EOF`. Si no tiene signo, `EOF` se convierte en 255 y la comparación con -1 nunca es verdadera.
</details>

**2.** ¿Qué imprime este programa con un archivo que contiene `"ab"`?

```c
int c;
while (!feof(f)) {
    c = fgetc(f);
    printf("%d ", c);
}
```

<details><summary>Respuesta</summary>

`97 98 -1`. Después de leer la `b` todavía no se intentó leer más allá del final, así que `feof` es falso. La tercera lectura devuelve `EOF` (-1) y recién ahí `feof` pasa a ser verdadero.
</details>

**3.** ¿Qué diferencia hay entre `"w"` y `"a"`? ¿Y qué pasa si abrís con `"w"` un archivo que querías leer?

<details><summary>Respuesta</summary>

`"w"` vacía el archivo al abrirlo y `"a"` escribe al final de lo que había. Abrir con `"w"` un archivo que se quería leer lo deja vacío: los datos se pierden aunque no se escriba nada.
</details>

**4.** Escribiste con `fprintf` a un archivo y el programa terminó con un error antes del `fclose`. El archivo quedó vacío. ¿Por qué?

<details><summary>Respuesta</summary>

La biblioteca guarda lo escrito en un buffer en memoria y lo pasa al sistema operativo cuando se llena, con `fflush` o con `fclose`. Si el programa termina de forma anormal (por ejemplo, con `SIGSEGV` o `abort`), el buffer se pierde. Un `return` desde `main` o `exit` sí vacían los buffers.
</details>

**5.** ¿Por qué los ejercicios reciben `FILE *in` en lugar de abrir el archivo adentro?

<details><summary>Respuesta</summary>

Porque así la función no depende de dónde vienen los datos: sirve para `stdin`, para un archivo o para un archivo temporal en las pruebas. Abrir y cerrar queda a cargo de quien llama, que es quien sabe el nombre y decide cuándo terminar. Es la misma idea que recibir un `Read` en Rust o un `InputStream` en Java.
</details>

## Ejercicios

Consignas completas en [`exercises.c`](exercises.c).

| # | Nivel | Ejercicio | Practicás |
|---|---|---|---|
| 1 | ★ | `count_chars` | El ciclo con `fgetc` y `EOF` |
| 2 | ★ | `copy_file`, `count_lines` | `fputc`, la última línea sin `'\n'` |
| 3 | ★ | `count_whitespace` | Contar en un arreglo |
| 4 | ★★ | `compact_spaces_file` | Recordar el carácter anterior |
| 5 | ★★ | `words_per_line` | Estado por línea y por palabra |
| 6 | ★★ | `write_numbers`, `read_numbers` | `fopen`, `fclose`, modos, `NULL` |
| 7 | ★★ | `stats_report` | `fscanf` y acumular sin guardar |
| 8 | ★★★ | `word_length_histogram` | Combinar estado, `isalpha` y un arreglo de contadores |
| 9 | ★★★ | `longest_line` | Dos pasadas con `rewind`, copiar sin desbordar |

En las pruebas, `in` y `out` son archivos temporales. Para probar a mano con la consola, escribí un `main` que llame a la función con `stdin` y `stdout`.

## Cómo correr

```powershell
cd C:\Projects\leng-prog\c
.\test.ps1 03-files-io
.\test.ps1 03-files-io ej8
.\test.ps1 03-files-io -Solutions
```

## Para defender en un examen

- `FILE *` es un manejador opaco. La consola son tres `FILE *` ya abiertos: `stdin`, `stdout`, `stderr`.
- `fgetc` devuelve `int` para poder representar `EOF`. Se pregunta por el resultado de la lectura, no por `feof`.
- `fopen` puede fallar y hay que revisar el `NULL`. Cada `fopen` necesita su `fclose`.
- `fscanf` devuelve cuántos valores asignó: se compara con la cantidad esperada.
