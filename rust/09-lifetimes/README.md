# 09 · Lifetimes

> Clases [Rust-05](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/Rust-05-smart-pointers.md) y [Rust-06](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/Rust-06-Lifetimes.md) · [Guía 5](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/guide-5.md) (programas 13–15)

## Qué tenés que dominar

- Qué es un lifetime y qué problema evita (*dangling references*).
- Leer y escribir anotaciones: `'a` en funciones, structs e `impl`.
- Las tres reglas de **elisión**: por qué casi nunca hay que escribirlas.
- `'static` y la diferencia entre "atado a `&self`" y "atado a `'a`".

## Teoría

### 1. El problema

```rust
let r;
{
    let x = 5;
    r = &x;          // E0597: `x` does not live long enough
}
println!("{r}");     // r apuntaría a memoria liberada
```

El *lifetime* de una referencia es la región del código en la que es válida. El **borrow checker** compara regiones: una referencia no puede vivir más que el dato al que apunta.

### 2. Anotaciones en funciones

```rust
fn longest(x: &str, y: &str) -> &str { … }   // E0106: missing lifetime specifier
```

El compilador analiza cada función **por separado, mirando sólo su firma**. Con dos referencias de entrada no sabe de cuál sale la salida, y por lo tanto cuánto vale. Hay que decírselo:

```rust
fn longest<'a>(x: &'a str, y: &'a str) -> &'a str { … }
```

Se lee así: *existe una región `'a` en la que `x` e `y` son válidas; el resultado es válido en esa región*. En la práctica, `'a` es la **intersección** (el más corto) de los lifetimes de los argumentos.

**Las anotaciones no cambian cuánto vive nada.** Sólo describen relaciones entre referencias, para que el compilador pueda verificar quien llama.

```rust
let string1 = String::from("long string");
let result;
{
    let string2 = String::from("xyz");
    result = longest(&string1, &string2);
}
println!("{result}");   // E0597: string2 no vive lo suficiente
```

Aunque en ejecución `result` sería `string1`, el compilador sólo conoce la firma: el resultado podría ser `string2`.

### 3. Parámetros que no hace falta anotar

```rust
fn find_by_prefix<'a>(items: &'a [String], prefix: &str) -> Option<&'a String>
```

Si la salida **nunca** sale de `prefix`, `prefix` no lleva `'a`. Ponérselo agregaría una restricción falsa: quien llama tendría que mantener vivo el prefijo mientras use el resultado.

### 4. Reglas de elisión

El compilador completa los lifetimes según tres reglas, en orden:

1. Cada parámetro referencia recibe **su propio** lifetime.
2. Si hay **exactamente una** referencia de entrada, su lifetime se asigna a **todas** las salidas.
3. Si uno de los parámetros es `&self` o `&mut self`, el lifetime de `self` se asigna a las salidas.

Si después de aplicarlas alguna salida sigue sin lifetime, aparece E0106.

| Firma escrita | Firma completa | ¿Compila sin anotar? |
|---|---|---|
| `fn first_word(s: &str) -> &str` | `fn first_word<'a>(s: &'a str) -> &'a str` | ✅ (regla 2) |
| `fn longest(x: &str, y: &str) -> &str` | — | ❌ (dos entradas) |
| `fn name(&self, other: &str) -> &str` | La salida queda atada a `&self` | ✅ (regla 3) |

### 5. Structs con referencias

```rust
struct Name<'a> { first: &'a str, last: &'a str }
```

Un `Name<'a>` **no puede vivir más** que el texto al que apunta. Se usa cuando querés una vista sobre datos ajenos sin copiarlos (parsers, tokenizadores).

En los `impl` hay que declarar el lifetime: `impl<'a> Name<'a> { … }`. Ahí aparece una sutileza:

```rust
fn last_name(&self) -> &str     // elisión: atado a &self, no puede sobrevivir al Name
fn last_name(&self) -> &'a str  // atado al texto original: sobrevive al Name
```

Con la segunda firma podés crear el `Name`, sacarle el apellido y descartar el `Name`. Lo mismo hace que `Tokenizer::next_token(&mut self) -> Option<&'a str>` permita guardar varios tokens a la vez.

### 6. `'static`

`'static` significa "válido durante todo el programa". Los literales (`"hola"`) son `&'static str` porque están dentro del binario. Cuidado con `T: 'static` como bound: significa que `T` **no contiene referencias de vida corta**, no que viva para siempre. Un `String` cumple `'static`.

### 7. Comparación con Haskell

Haskell no tiene lifetimes: el GC mantiene vivo todo lo que siga siendo alcanzable, así que no puede haber *dangling references*. Rust obtiene la misma garantía **sin GC**, a cambio de que el programador describa en las firmas de qué datos dependen las referencias.

## Errores típicos

| Error | Mensaje | Causa |
|---|---|---|
| E0106 | `missing lifetime specifier` | Salida con referencia que la elisión no resuelve |
| E0597 | `x does not live long enough` | El dato muere mientras la referencia sigue en uso |
| E0515 | `cannot return reference to local variable` | Devolver `&` a algo creado dentro de la función. Devolvé el valor (`String`) |
| E0499 / E0502 | `cannot borrow … as mutable more than once` | Una salida atada a `&mut self` mantiene vivo el préstamo |

## Preguntas de teoría

**1.** ¿Por qué `first_word(s: &str) -> &str` compila sin anotaciones y `longest(x: &str, y: &str) -> &str` no?

<details><summary>Respuesta</summary>

Por la regla 2 de elisión: con una única referencia de entrada, la salida recibe su lifetime. En `longest` hay dos entradas, la regla 2 no aplica y no hay `self` (regla 3). El compilador no puede adivinar y pide `'a` (E0106).
</details>

**2.** (Guía 5, programa 15) ¿Por qué `fn longer(s1: &String, s2: &String) -> &String` no compila y cuál es la firma correcta?

<details><summary>Respuesta</summary>

Por lo mismo que `longest`: la salida podría venir de cualquiera de las dos entradas. Firma: `fn longer<'a>(s1: &'a String, s2: &'a String) -> &'a String`.
</details>

**3.** ¿Se puede arreglar `fn dangle() -> &String { let s = String::from("hi"); &s }` agregando `'a` o `'static`?

<details><summary>Respuesta</summary>

No. `s` se libera al terminar la función, y ninguna anotación cambia eso: las anotaciones describen, no extienden. Se arregla devolviendo el `String` por valor (transfiriendo el ownership).
</details>

**4.** En el ejemplo de la clase, `result = longest(&string1, &string2)` dentro de un bloque y `println!("{result}")` fuera no compila, aunque `string1` es más largo. ¿Por qué?

<details><summary>Respuesta</summary>

El compilador no ejecuta el código: razona con la firma. Esta dice que el resultado vive lo que el **más corto** de los dos argumentos, y `string2` muere al cerrar el bloque. Para el compilador, `result` podría apuntar a `string2`.
</details>

**5.** ¿Qué significa `struct Name<'a> { first: &'a str }`? ¿Qué pasa si el `String` original se libera antes que el `Name`?

<details><summary>Respuesta</summary>

Que el struct guarda una referencia y no puede vivir más que el dato apuntado. Si el `String` se liberara antes, el compilador lo rechaza (E0597). En Rust seguro no hay forma de que un `Name` quede apuntando a memoria liberada.
</details>

**6.** ¿Qué diferencia hay entre `fn longest_word(&self) -> &str` y `fn longest_word(&self) -> &'a str` en `impl<'a> Highlighter<'a>`?

<details><summary>Respuesta</summary>

En la primera, la elisión (regla 3) ata el resultado al préstamo de `self`, así que no puede sobrevivir al `Highlighter`. En la segunda, el resultado está atado al texto original y sobrevive al `Highlighter`. La segunda es más flexible, y es correcta porque la palabra sale de `self.text: &'a str`.
</details>

## Ejercicios

Consignas completas en [`src/exercises.rs`](src/exercises.rs). Las firmas ya traen los lifetimes: **antes de resolver, tapalas e intentá escribirlas**.

| # | Nivel | Ejercicio | Practicás |
|---|---|---|---|
| 1 | ★ | `longest`, `longer` | El ejemplo canónico (Guía 5, programa 15) |
| 2 | ★ | `find_by_prefix` | Anotar sólo el parámetro del que sale la salida |
| 3 | ★ | `weekday_name` | `'static` |
| 4 | ★★ | `Name<'a>`, `parse_name` | Struct con referencias, `&'a str` contra `&self` |
| 5 | ★★ | `split_once_at` | Elisión con una tupla de salida |
| 6 | ★★ | `Highlighter<'a>` | Resultados que sobreviven al struct |
| 7 | ★★★ | `shortest_and_longest` | Dos lifetimes: el del slice y el de su contenido |
| 8 | ★★★ | `Tokenizer<'a>` + `Iterator` | `&mut self` que devuelve `&'a str` |
| 9 | ★★★ | `Config<'a>` | Parsear sin copiar texto |

## Cómo correr

```powershell
cd C:\Projects\leng-prog\rust
cargo test -p lifetimes
cargo test -p lifetimes --features solutions
```

## Para defender en un examen

- Un lifetime es una **región de validez**, y el borrow checker verifica que ninguna referencia la exceda.
- `'a` en una firma es un **contrato**: cuánto vive la salida, en función de las entradas. No hace vivir a nada más tiempo.
- Si el compilador pide un lifetime, preguntate: *¿de qué parámetro sale esta referencia?* Ese parámetro y la salida comparten `'a`.
