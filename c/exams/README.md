# Exámenes integradores de C

Dos parciales simulados que combinan varios temas. Hacelos cuando termines los temas 01 a 09, con tiempo y sin mirar las soluciones.

| Examen | Tiempo | Temas que integra |
|---|---|---|
| [1 · Agenda de turnos](#examen-1--agenda-de-turnos) | 2 h | 01 a 07: validar entrada, structs, `malloc` de cadenas, lista enlazada ordenada, archivos de salida |
| [2 · Buffer de texto](#examen-2--buffer-de-texto) | 2 h 30 min | 02, 06, 08 y 09: arreglo dinámico, `realloc`, `memmove`, aritmética de punteros, fallas de memoria |

**Condiciones de los dos:**

- Toda reserva puede fallar. Los tests inyectan fallas de `malloc`/`realloc`: si una reserva falla, la estructura tiene que quedar **exactamente** como estaba y no puede quedar memoria sin liberar.
- Los tests corren con AddressSanitizer y UBSan: un acceso fuera de rango, un uso después de `free` o un `memcpy` con regiones superpuestas hacen fallar el ejercicio aunque el resultado parezca correcto.
- El puntaje de cada ejercicio se obtiene sólo si el ejercicio queda `[OK]`. Las preguntas de teoría se contestan por escrito.

```powershell
cd C:\Projects\leng-prog\c
.\test.ps1 exams/1-agenda
.\test.ps1 exams/1-agenda ej2
.\test.ps1 exams/2-text-buffer -Solutions
```

---

## Examen 1 · Agenda de turnos

Un consultorio guarda los turnos del día en una lista enlazada ordenada por hora de inicio. Cada turno tiene una copia propia del nombre del paciente. Tipos en [`1-agenda/exercises.h`](1-agenda/exercises.h), consignas completas en [`1-agenda/exercises.c`](1-agenda/exercises.c).

| # | Pts | Funciones | Integra |
|---|---|---|---|
| 1 | 15 | `parse_time`, `to_minutes`, `from_minutes` | Validar una cadena carácter por carácter, structs por valor (temas 02, 04, 05) |
| 2 | 30 | `agenda_init`, `agenda_add` | Validar antes de reservar, copia del nombre, inserción ordenada con `Appointment **`, deshacer si falla la segunda reserva (temas 06, 07) |
| 3 | 15 | `agenda_cancel`, `agenda_free` | Borrar de una lista y liberar todo lo del nodo (tema 07) |
| 4 | 20 | `agenda_print`, `agenda_first_gap` | `fprintf` con formato, recorrer una lista ordenada buscando un hueco (temas 03, 07) |
| T | 20 | Preguntas de teoría | |

### Preguntas de teoría (5 pts cada una)

**1.** `agenda_add` reserva el nodo y después la copia del nombre. ¿Qué tenés que hacer si la segunda reserva falla? ¿Por qué conviene validar los horarios antes de reservar?

<details><summary>Respuesta</summary>

Liberar el nodo que ya se había reservado y devolver `AGENDA_NO_MEMORY`. Si no, ese bloque queda inaccesible (una fuga). Validar primero hace que los errores de validación no tengan nada que deshacer, y que `next_id` y la lista no se toquen hasta que se sabe que el turno entra.
</details>

**2.** ¿Por qué `Appointment` guarda `char *patient` con una copia y no el puntero que recibe `agenda_add`? ¿Qué pasaría con un turno si quien llama reutiliza su buffer?

<details><summary>Respuesta</summary>

El puntero recibido es de quien llama: puede ser un arreglo local que deja de existir al volver, o un buffer que después se sobrescribe (el test cambia `buffer[0]` y verifica que el turno siga diciendo "Dani"). Con la copia, la agenda es dueña de su memoria y la libera en `agenda_cancel` y `agenda_free`. Es la diferencia entre `&str` y `String` en Rust.
</details>

**3.** Insertar ordenado con un `Appointment **link` evita el caso especial de "insertar al principio". Explicá por qué.

<details><summary>Respuesta</summary>

`link` apunta al **puntero** que hay que cambiar: al principio es `&agenda->head` y después es `&nodo->next`. Al terminar de avanzar, `node->next = *link; *link = node;` sirve igual en los dos casos. Con un `Appointment *` haría falta distinguir si el nuevo nodo va antes de `head`.
</details>

**4.** ¿Qué diferencia hay entre `agenda_free(&agenda)` y `free(agenda.head)`?

<details><summary>Respuesta</summary>

`free(agenda.head)` libera sólo el primer nodo: su nombre y todos los nodos siguientes quedan sin liberar, y `agenda.head` queda colgando (apunta a memoria liberada). `agenda_free` recorre la lista guardando `next` **antes** de liberar cada nodo, libera también cada `patient`, y deja `head` en `NULL`.
</details>

---

## Examen 2 · Buffer de texto

Un editor guarda el texto en un `TextBuffer`: un bloque del heap que crece con `realloc`, como un `String` de Rust. Tipos en [`2-text-buffer/exercises.h`](2-text-buffer/exercises.h), consignas completas en [`2-text-buffer/exercises.c`](2-text-buffer/exercises.c).

| # | Pts | Funciones | Integra |
|---|---|---|---|
| 1 | 25 | `tb_init`, `tb_text`, `tb_reserve`, `tb_append`, `tb_free` | Capacidad que se duplica, el patrón seguro de `realloc`, overflow de `size_t` (temas 06, 08) |
| 2 | 20 | `tb_insert`, `tb_erase` | Correr texto dentro del mismo bloque con `memmove`, `data + pos` (temas 08, 09) |
| 3 | 20 | `tb_replace_all` | Contar y después construir, resta de punteros para medir tramos (temas 06, 09) |
| 4 | 15 | `tb_take_line` | Reservar antes de modificar, `memchr`, devolver memoria que libera quien llama (temas 06, 09) |
| T | 20 | Preguntas de teoría | |

### Preguntas de teoría (5 pts cada una)

**1.** ¿Por qué `b->data = realloc(b->data, cap);` está mal? Escribí la forma correcta.

<details><summary>Respuesta</summary>

Si `realloc` falla devuelve `NULL` **sin liberar** el bloque original. Al asignar directo se pierde el único puntero a ese bloque (fuga) y el buffer queda con `data == NULL` pero `len` y `cap` viejos. Lo correcto:

```c
char *grown = realloc(b->data, cap);
if (grown == NULL) return false;   /* b sigue intacto */
b->data = grown;
b->cap = cap;
```
</details>

**2.** En `tb_insert`, ¿por qué hay que usar `memmove` y no `memcpy`? ¿Qué reporta AddressSanitizer si usás `memcpy`?

<details><summary>Respuesta</summary>

Para insertar en `pos` hay que correr el tramo `[pos, len]` (con el `'\0'`) `length` posiciones a la derecha, **dentro del mismo bloque**: origen y destino se superponen. `memcpy` no lo admite (comportamiento indefinido: puede pisar bytes antes de leerlos). `memmove` sí. ASan lo reporta como `memcpy-param-overlap`.
</details>

**3.** ¿Por qué la capacidad se duplica en lugar de crecer lo justo? ¿Cuánto cuesta, en promedio, cada `tb_append` de un carácter?

<details><summary>Respuesta</summary>

Si creciera lo justo, cada `append` haría un `realloc` que puede copiar todo el texto: agregar `n` caracteres costaría O(n²). Al duplicar, las copias suman como mucho 16 + 32 + … + n < 2n, así que cada `append` cuesta O(1) **amortizado**. Es la misma estrategia que `Vec` y `String` en Rust.
</details>

**4.** `tb_text` devuelve un `const char *` que apunta dentro del buffer. ¿Qué pasa si guardás ese puntero, hacés un `tb_append` y después lo usás? ¿Cómo lo evita Rust?

<details><summary>Respuesta</summary>

El `tb_append` puede llamar a `realloc`, que mueve el bloque y libera el viejo: el puntero guardado queda colgando y usarlo es *use after free* (ASan: `heap-use-after-free`). En Rust, `as_str()` devuelve un `&str` que toma prestado el `String`, y el *borrow checker* no permite llamar a `push_str` (que necesita `&mut`) mientras ese préstamo esté vivo.
</details>
