# 02 · Enums, `Option` y `Result`

> Clase [Rust-01](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/Rust-01.md) (segunda mitad) · [Guía 4](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/guide-4.md) (cuadrática, complejos, factorial, búsqueda binaria, Fraile Muerto)

## Qué tenés que dominar

- Definir enums cuyas variantes cargan datos y recorrerlos con `match` exhaustivo.
- Representar la ausencia con `Option<T>` y el error con `Result<T, E>`, en lugar de valores centinela como `-1` o `null`.
- Elegir entre `match`, `if let`, `unwrap_or`, `map` y `?` según lo que necesites.
- Diseñar tus propios tipos de error como enums.

## Teoría

### 1. Enums: tipos suma

Un `enum` es un tipo que vale **exactamente una** de sus variantes. Cada variante puede cargar datos distintos:

```rust
enum Shape {
    Circle(f64),                          // variante tupla
    Rect { width: f64, height: f64 },     // variante con campos nombrados
    Empty,                                // variante sin datos
}
```

Es el mismo concepto que `data Shape = Circle Double | Rect Double Double | Empty` en Haskell (tipo suma o *tagged union*). En C, un `enum` es sólo un número, y para cargar datos hace falta un `union` más un campo que diga cuál está activo. Rust verifica ese campo por vos.

### 2. `match`: exhaustivo y con patrones

```rust
fn area(s: &Shape) -> f64 {
    match s {
        Shape::Circle(r) => 3.14 * r * r,
        Shape::Rect { width, height } => width * height,
        Shape::Empty => 0.0,
    }
}
```

- **Exhaustivo**: si falta una variante, no compila (E0004). Al agregar una variante nueva, el compilador te señala cada `match` que hay que actualizar.
- `_` captura todo lo demás. `x @ 1..=9` liga y además compara con un rango. `A | B` une alternativas. `Some(n) if n > 0` agrega una guarda.
- `match` es una expresión: todos los brazos deben devolver el mismo tipo.

### 3. `Option<T>`: puede no haber valor

```rust
enum Option<T> { Some(T), None }   // definido en la biblioteca estándar
```

En Rust no hay `null`. Si un valor puede faltar, el tipo lo dice (`Option<i32>` no es un `i32`) y el compilador no te deja usarlo como si siempre estuviera.

| Método | Usalo cuando… | Si es `None` |
|---|---|---|
| `match` / `if let` | Hay que hacer cosas distintas en cada caso | Corre tu rama de `None` |
| `unwrap()` | Es **imposible** que sea `None` (o estás depurando) | *Panic* |
| `expect("msg")` | Igual que `unwrap`, pero documenta por qué no puede fallar | *Panic* con `msg` |
| `unwrap_or(d)` | Hay un valor por defecto razonable | Devuelve `d` |
| `unwrap_or_else(f)` | El valor por defecto es caro de calcular | Devuelve `f()` |
| `map(f)` | Querés transformar el valor sólo si existe | Sigue siendo `None` |
| `and_then(f)` | `f` también devuelve un `Option` (encadenar) | Sigue siendo `None` |
| `ok_or(err)` | Querés convertirlo en `Result` | `Err(err)` |
| `filter(p)` | Querés descartar el valor si no cumple `p` | `None` |

> En las diapositivas aparece `expect_or`, pero ese método no existe en la biblioteca estándar. Lo que describe esa fila es `unwrap_or`.

### 4. `Result<T, E>`: puede fallar

```rust
enum Result<T, E> { Ok(T), Err(E) }

fn divide(a: f64, b: f64) -> Result<f64, String> {
    if b == 0.0 { Err("divide by zero".to_string()) } else { Ok(a / b) }
}
```

`Option` dice *"no hay valor"* y `Result` dice *"no hay valor, y este es el motivo"*. Ambos tienen `map`, `unwrap_or`, `and_then`, etc. `Result` agrega `map_err` para transformar el error.

### 5. El operador `?` (extra, no está en las diapositivas)

Dentro de una función que devuelve `Result` (u `Option`), `expr?` significa *"si es `Err`/`None`, devolvelo ya; si es `Ok(v)`/`Some(v)`, seguí con `v`"*:

```rust
fn parse_and_double(s: &str) -> Result<i32, std::num::ParseIntError> {
    let n = s.parse::<i32>()?;   // si falla, la función devuelve ese Err
    Ok(n * 2)
}
```

Sin `?`, cada llamada que puede fallar necesita su propio `match`.

### 6. Tuple structs y structs

```rust
#[derive(Debug)]
struct Complex(f64, f64);       // tuple struct: campos .0 y .1
let z = Complex(3.0, 4.0);
println!("{:?}", z);            // Complex(3.0, 4.0) gracias a derive(Debug)
```

`#[derive(Debug, PartialEq, Clone, Copy)]` genera implementaciones automáticas. Sin `PartialEq` no podés usar `==` ni `assert_eq!`. Los traits se ven a fondo en el tema 05.

## Errores típicos

| Error | Causa | Arreglo |
|---|---|---|
| E0004 `non-exhaustive patterns: None not covered` | Falta un brazo | Agregalo o usá `_` (con cuidado) |
| E0308 `expected i32, found Option<i32>` | Usaste un `Option` como si fuera el valor | `match`, `unwrap_or`, `?` |
| E0369 `binary operation == cannot be applied` | Falta `PartialEq` en tu tipo | `#[derive(PartialEq)]` |
| E0277 `the ? operator can only be used in a function that returns Result or Option` | `?` dentro de `main` o de una función que devuelve otra cosa | Cambiar el tipo de retorno o usar `match` |

## Preguntas de teoría

**1.** ¿Por qué `Option<T>` es mejor que devolver `-1` cuando una búsqueda falla?

<details><summary>Respuesta</summary>

Con `-1` el "no encontrado" es un número válido del tipo: el compilador no puede saber si lo verificaste, y `-1` puede ser también un resultado legítimo (por ejemplo, en una búsqueda de enteros negativos). Con `Option<usize>` el tipo distingue los dos casos y te obliga a tratarlos antes de usar el índice. Es el mismo argumento que se usa contra `null`.
</details>

**2.** ¿Cuándo está bien usar `unwrap()`?

<details><summary>Respuesta</summary>

Cuando un invariante garantiza que el valor existe y un `None` sería un bug del programa: por ejemplo, `"42".parse::<i32>().unwrap()` con un literal fijo, o en pruebas y prototipos. En ese caso conviene `expect("por qué no puede fallar")`. Si el `None` puede ocurrir con datos del usuario, hay que manejarlo.
</details>

**3.** ¿Qué diferencia hay entre `map` y `and_then` en un `Option`?

<details><summary>Respuesta</summary>

`map(f)` usa una `f: T -> U` y devuelve `Option<U>`. `and_then(f)` usa una `f: T -> Option<U>` y devuelve `Option<U>`, sin anidar. Si usaras `map` con una función que devuelve `Option`, obtendrías `Option<Option<U>>`. En Haskell, `and_then` corresponde a `>>=` en la mónada `Maybe`.
</details>

**4.** En la cuadrática con `enum QuadraticResult`, ¿qué ganás frente a devolver siempre una tupla `(f64, f64)`?

<details><summary>Respuesta</summary>

El tipo documenta los tres casos posibles, y quien llama está obligado a considerarlos (el `match` debe ser exhaustivo). Con una tupla no hay forma de expresar "una sola raíz" o "raíces complejas" sin convenciones informales, como repetir el valor o devolver `NaN`.
</details>

**5.** ¿Qué imprime este código, y por qué compila aunque `n` es `Option<i32>`?

```rust
let n: Option<i32> = Some(3);
match n { Some(x) if x > 5 => println!("grande"), Some(_) => println!("chico"), None => println!("nada") }
```

<details><summary>Respuesta</summary>

Imprime `chico`. El primer brazo tiene una guarda que no se cumple, así que se prueba el siguiente. `Some(_)` encaja con cualquier `Some`. El `match` es exhaustivo porque, sumando todos los brazos, se cubren `Some` y `None`.
</details>

## Ejercicios

Consignas completas en [`src/exercises.rs`](src/exercises.rs).

| # | Nivel | Ejercicio | Practicás |
|---|---|---|---|
| 1 | ★ | `next_light`, `action` | `match` exhaustivo sobre un enum simple |
| 2 | ★ | `safe_divide` | Construir un `Result` |
| 3 | ★ | `describe_option`, `double_or_zero`, `add_options` | Tres formas de consumir un `Option` |
| 4 | ★★ | `solve_quadratic_real` | `Option` con una tupla adentro |
| 5 | ★★ | `solve_quadratic` | Enum con datos, tuple struct `Complex` |
| 6 | ★★ | `checked_factorial` | Enum de errores, `checked_mul`, `?` |
| 7 | ★★ | `mod_inverse` | `Option` como resultado de una búsqueda |
| 8 | ★★ | `binary_search` | Índices `usize` sin overflow, `Option<usize>` |
| 9 | ★★★ | `course_status`, `final_grade` | Modelar reglas de negocio con enums y `Option` |
| 10 | ★★★ | `parse_command` | Parsear texto, errores con datos, `?` y `ok_or` |

## Cómo correr

```powershell
cd C:\Projects\leng-prog\rust
cargo test -p enums-option-result
cargo test -p enums-option-result ej9
cargo test -p enums-option-result --features solutions
```

## Para defender en un examen

- *"¿`Option` o `Result`?"* `Option` si la ausencia es normal y no necesita explicación (buscar, `get`). `Result` si quien llama necesita saber qué falló.
- *"¿Por qué el `match` tiene que ser exhaustivo?"* Para que ningún caso quede sin tratar en silencio. Si después agregás una variante, el compilador te marca todos los lugares que hay que actualizar.
- **Relación con Haskell**: `Option` = `Maybe`, `Result` = `Either` (con `Ok` = `Right` y `Err` = `Left`), y `enum` con datos = `data` con constructores.
