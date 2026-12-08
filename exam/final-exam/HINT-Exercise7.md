# HINT: Ejercicio 7 (referencias, alcance y duración en Rust)

> Esto es una pista, no la resolución. Los ejemplos usan **otros nombres y valores** (`r`, `n`, `2.5`, `total`)
> a propósito, para que vos armes la versión con `p`, `x` y `7`.

---

## 0. La consigna, desarmada

> *"El siguiente código Rust contiene errores. Señalá todos los problemas y escribí una versión que
> imprima 7 usando una referencia válida. Explicá el alcance de las variables y la duración del valor
> referenciado."*

```rust
let p: &int;
{
    let x = 7;
    let p = &x;
}
println("{p}")
```

| Frase de la consigna | Qué te piden | Qué tenés que saber |
|---|---|---|
| señalá **todos** los problemas | una lista, línea por línea | tipos, `let`, macros, préstamos |
| una versión que imprima 7 | código que compile y funcione | dónde declarar cada cosa |
| usando una referencia válida | `p` tiene que seguir siendo una referencia (`&...`) | imprimir `x` directo no vale |
| alcance de las variables | desde dónde hasta dónde existe cada nombre | bloques `{ }` |
| duración del valor referenciado | hasta cuándo existe el dato al que apunta `p` | ownership + lifetimes |

Hay **4 problemas** (dos de "escritura" y dos de fondo) y **un detalle discutible**.
El compilador los muestra **por etapas**: cada vez que arreglás uno, puede aparecer otro que antes estaba tapado.

---

## 1. Revisión línea por línea: qué preguntarte

### Línea 1 · `let p: &int;`

- ¿Existe el tipo `int` en Rust? Repasá la lista de enteros en
  [`rust/01-basics/README.md`](../../rust/01-basics/README.md), sección *3. Tipos numéricos*.
  ¿Qué tipo tiene por defecto un literal entero como `7`?
- ¿Es un problema declarar `p` **sin valor y sin `mut`**? No: Rust permite `let r;` y asignarle
  **una sola vez** más adelante. Lo que no permite es **leerla** antes de asignarle algo.

### Línea 4 · `let p = &x;` ← la trampa principal

Compará estos dos fragmentos:

```rust
let total: i32;          // (A) declara total, sin valor
{
    let total = 5;       // (B) ¿le asigna a (A) o crea OTRA variable?
}
println!("{total}");     // ¿cuál total se imprime acá?
```

```rust
let total: i32;          // (A)
{
    total = 5;           // (C) ¿y esto?
}
println!("{total}");
```

- `let` **siempre** crea una variable nueva. Si ya había otra con el mismo nombre, la nueva la tapa:
  eso es *shadowing* ([`rust/01-basics/README.md`](../../rust/01-basics/README.md), sección *2. Variables*).
- Sin `let`, es una **asignación** a la variable que ya existía.
- En (B), la variable de adentro desaparece al cerrar `}`. Cuando llega el `println!`,
  ¿alguien le asignó algo a la de afuera?

El primer fragmento no compila (`used binding 'total' isn't initialized`, E0381) y además da un
*warning* de variable sin usar. Preguntas para el ejercicio:

1. ¿Cuántas variables llamadas `p` hay? ¿Dónde empieza y dónde termina cada una?
2. ¿Cuál de las dos `p` usa el `println`?
3. ¿Sobre cuál `p` sería el *warning* de variable sin usar, y por qué?

### Línea 6 · `println("{p}")`

- `println` es una **macro**, no una función. ¿Cómo se invoca una macro en Rust?
- Falta el `;`. ¿Es un error? **Depende de dónde esté la línea.** En Rust todo bloque es una expresión,
  y la última expresión sin `;` es el valor del bloque
  ([`rust/01-basics/README.md`](../../rust/01-basics/README.md), sección *1*):
  - si es la **última línea de `main`**, compila (el bloque vale `()`, que es justo lo que devuelve `main`);
  - si viene **otra sentencia después**, no compila (`expected ';'`).

  En el examen mencionalo como detalle y justificá los dos casos.

---

## 2. El problema de fondo: alcance vs. duración

Supongamos que ya arreglaste lo anterior y adentro del bloque usaste una **asignación** en vez de `let`.
**Sigue sin compilar.** Este ejemplo tiene el mismo problema, con otros nombres:

```rust
let r: &f64;            // ──────────────────┐ alcance de r
{                       //                   │
    let n = 2.5;        // ──┐ n existe      │
    r = &n;             //   │ r apunta a n  │
}                       // ──┘ n se libera   │
println!("{r}");        //   ← se usa r      │  ¿a qué apunta r acá?
                        // ──────────────────┘
```

Error: `` `n` does not live long enough `` (E0597).

La consigna te pide **distinguir** estos tres conceptos:

| Concepto | Qué es | En el ejemplo |
|---|---|---|
| **Alcance** (*scope*) de una variable | desde su `let` hasta la `}` del bloque donde se declaró | `n`: del `let n` a la `}` interna. `r`: hasta el final |
| **Duración** del valor | lo que vive su dueño: cuando termina el alcance del dueño, el valor se libera (*drop*) | el `2.5` muere en la `}` interna, porque su dueño es `n` |
| **Lifetime de la referencia** | desde que se crea el préstamo hasta su **último uso** | `&n`: desde `r = &n` hasta el `println!` |

La regla del *borrow checker*:

> Una referencia no puede vivir más que el valor al que apunta.
> El lifetime del préstamo tiene que quedar **contenido** en la duración del valor.

En el dibujo, el corchete del préstamo (de `r = &n` al `println!`) se sale del corchete de `n`.
En C esto compilaría y `r` sería un **dangling pointer** (el mismo concepto de la pregunta teórica
del ejercicio 2). Rust lo frena **en tiempo de compilación**.

Teoría: [`rust/09-lifetimes/README.md`](../../rust/09-lifetimes/README.md), sección *1. El problema*
(es casi este mismo ejemplo), y [`rust/03-ownership-borrowing/README.md`](../../rust/03-ownership-borrowing/README.md),
sección *4. Préstamos*.

---

## 3. Cómo arreglarlo: dos estrategias

La idea es una sola: **que todos los usos de la referencia ocurran mientras el valor sigue vivo**.
Hay dos formas de lograrlo. Pensalas con el dibujo de corchetes:

1. **Alargar la vida del valor**: que el dato viva en un bloque que también contenga al `println!`.
   ¿Dónde tendría que estar su `let`?
2. **Usar la referencia antes**: que el `println!` ocurra antes de que el valor muera.
   ¿Dónde tendría que estar el `println!`?

Las dos son válidas si cumplen la consigna: **imprimen 7** y lo hacen **a través de una referencia**.

⚠️ Esto **no** arregla nada:

- Agregarle `mut` a `p`: el problema no es de mutabilidad.
- Imprimir `x` directamente: imprime 7, pero no usa ninguna referencia, así que no cumple la consigna.

---

## 4. Esqueleto para completar

```rust
fn main() {
    // 1. Declarar el valor (¿en qué bloque, para que viva lo suficiente?).

    // 2. Crear la referencia, con el tipo correcto: &???

    // 3. Imprimirla con la macro correcta, mientras el valor sigue vivo.
}
```

Preguntas de control (sin respuesta acá):

1. Escribí la lista de problemas del código original. ¿Encontraste los 4 y el detalle?
2. En tu versión, marcá con corchetes el alcance de `x`, el de `p` y el lifetime del préstamo `&x`.
   ¿El préstamo queda adentro de la vida de `x`?
3. ¿Qué error da el compilador si **solo** cambiás `int` y `println`? ¿Por qué todavía no es el de lifetime?
4. ¿Por qué Rust puede detectar esto al compilar y C no? Conectalo con el ejercicio 2 y con el *ownership*.

### Cómo comprobarlo

Escribí tu versión en `Exercise7.rs` (dentro de `fn main() { ... }`) y compilala sola:

```powershell
rustc --edition 2021 Exercise7.rs
.\Exercise7.exe        # tiene que imprimir 7
```

Probá también a compilar el código **original** y arreglarlo de a un error por vez. Así ves cómo
aparecen los errores por etapas.
