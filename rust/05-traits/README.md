# 05 · Traits

> Clase [Rust-03](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/Rust-03-methods-and-traits.md) (traits y herencia de traits) · [Guía 6](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/guide-6.md) (ejercicios 4 y 5)

## Qué tenés que dominar

- Definir un trait con métodos requeridos y métodos por defecto.
- Implementarlo para tus tipos **y para tipos ajenos**, y conocer el límite de la *orphan rule*.
- Usar supertraits (`trait B: A`).
- Implementar los traits estándar que hacen funcionar `{}`, `==`, `<`, `+`, `into()` y `for`.

## Teoría

### 1. Qué es un trait

> Un trait define un conjunto de funciones que comparten varios tipos.

```rust
trait Named {
    fn first_name(&self) -> &str;          // requerido
    fn last_name(&self) -> &str;           // requerido
    fn full_name(&self) -> String {        // por defecto: usa los requeridos
        format!("{} {}", self.first_name(), self.last_name())
    }
}

impl Named for Person {
    fn first_name(&self) -> &str { &self.0 }
    fn last_name(&self) -> &str { &self.1 }
}   // full_name se hereda
```

Un tipo puede **reemplazar** un método por defecto si lo redefine en su `impl`.

### 2. Los traits son abiertos

A diferencia de una `interface` de Java, que se declara en la clase (`class X implements I`), un trait se implementa **por separado**. Por eso podés:

- implementar **tu** trait para tipos ajenos: `impl Describe for i32`;
- implementar un trait ajeno para **tu** tipo: `impl Display for Fraction`.

Lo que no podés hacer es implementar un trait ajeno para un tipo ajeno (`impl Display for Vec<i32>`). Esa es la ***orphan rule*** (coherencia): garantiza que dos crates distintos no puedan dar implementaciones contradictorias. La salida habitual es un *newtype*: `struct MyVec(Vec<i32>)`.

### 3. Supertraits

```rust
trait Student: Person { fn university(&self) -> String; }
```

Para implementar `Student` hay que implementar también `Person`. A cambio, el código que recibe un `T: Student` puede llamar a los métodos de `Person`. No es herencia de datos: no hay campos ni `super`, sólo un **requisito** entre traits.

### 4. Traits de la biblioteca estándar

| Trait | Habilita | ¿Derivable? | Nota |
|---|---|---|---|
| `Debug` | `{:?}` | Sí | Para depurar |
| `Display` | `{}`, `.to_string()` | **No** | Formato para el usuario: lo decidís vos |
| `Clone` / `Copy` | `.clone()` / copia implícita | Sí | `Copy` requiere `Clone` |
| `PartialEq` / `Eq` | `==`, `!=` | Sí | `Eq` agrega reflexividad total (`f64` no la tiene: `NaN != NaN`) |
| `PartialOrd` / `Ord` | `<`, `>`, `sort` | Sí | `Ord` exige orden total, por eso `f64` sólo es `PartialOrd` |
| `Default` | `T::default()` | Sí | |
| `From<T>` / `Into<T>` | Conversiones | No | Implementás `From` y la biblioteca te da `Into` |
| `Add`, `Sub`, `Mul`… | `+`, `-`, `*` | No | Tienen un **tipo asociado** `Output` |
| `Iterator` | `for`, `map`, `sum`… | No | Implementás `next` y obtenés unos 70 métodos |
| `Drop` | Código al liberar | No | Destructor (RAII) |

El `derive` genera una implementación **estructural**, campo por campo, y en el orden en que están declarados. Si la semántica es otra (por ejemplo, 1/2 == 2/4), implementalo a mano.

### 5. Tipos asociados

```rust
trait Iterator { type Item; fn next(&mut self) -> Option<Self::Item>; }
impl Iterator for Countdown { type Item = u32; fn next(&mut self) -> Option<u32> { … } }
```

Un tipo asociado es un "hueco" de tipo que fija cada implementación. Es distinto de un genérico `Iterator<T>`, porque un tipo implementa `Iterator` **una sola vez** y con un único `Item`.

### 6. Traits de Rust y type classes de Haskell

| Rust | Haskell |
|---|---|
| `trait Shape { fn area(&self) -> f64; }` | `class Shape a where area :: a -> Double` |
| `impl Shape for Circle { … }` | `instance Shape Circle where …` |
| Método por defecto | Definición por defecto en la clase |
| `trait Ord: Eq + PartialOrd` | `class Eq a => Ord a` |
| `#[derive(PartialEq, Debug)]` | `deriving (Eq, Show)` |
| `Display` | `Show` |
| Orphan rule | *Orphan instances* (en Haskell se permiten, con un warning) |

## Preguntas de teoría

**1.** ¿En qué se diferencia un trait de una `interface` de Java?

<details><summary>Respuesta</summary>

(1) Es **abierto**: se puede implementar para tipos existentes sin modificarlos, incluso para `i32`. (2) Puede tener métodos por defecto, y también funciones asociadas y tipos asociados. (3) Se usa sobre todo con **genéricos**, que se resuelven en compilación (dispatch estático, monomorfización), mientras que en Java las interfaces se despachan en ejecución. Con `dyn Trait` también existe el despacho dinámico (tema 10).
</details>

**2.** ¿Por qué `#[derive(PartialEq)]` no sirve para `Fraction` sin normalizar?

<details><summary>Respuesta</summary>

Porque compararía campo a campo: `{1, 2}` contra `{2, 4}` daría `false`. La igualdad de fracciones es `a·d == c·b`. Lo mismo pasa con `PartialOrd`: el derive compararía primero los numeradores (orden lexicográfico), y eso no es el orden de los racionales.
</details>

**3.** ¿Por qué `f64` implementa `PartialOrd` pero no `Ord`? ¿Qué consecuencia tiene?

<details><summary>Respuesta</summary>

Porque `NaN` no es comparable con nada, ni siquiera consigo mismo, así que no hay orden total. Consecuencia: `vec_of_f64.sort()` no compila, porque exige `Ord`. Hay que usar `sort_by(|a, b| a.partial_cmp(b).unwrap())` o `f64::total_cmp`.
</details>

**4.** ¿Se puede escribir `impl fmt::Display for Vec<i32>`? ¿Y `impl Describe for Vec<i32>` con tu trait `Describe`?

<details><summary>Respuesta</summary>

El primero no (E0117, orphan rule), porque tanto `Display` como `Vec` son ajenos. El segundo sí, porque el trait es tuyo. Para el primero se usa un *newtype*: `struct Numbers(Vec<i32>); impl Display for Numbers { … }`.
</details>

**5.** Implementaste sólo `next` para `Countdown`. ¿Por qué podés llamar a `.sum()`, `.collect()` y `.take(3)`?

<details><summary>Respuesta</summary>

Porque son **métodos por defecto** del trait `Iterator`, escritos en función de `next`. Es el mismo mecanismo que `full_name` en `Named`, pero a gran escala.
</details>

**6.** `a + b` con `a, b: Complex`. ¿Qué llamada hace realmente Rust? ¿Por qué `add` recibe `self` y no `&self`?

<details><summary>Respuesta</summary>

`Add::add(a, b)`. Recibe `self` por valor porque el operador consume sus operandos: con tipos `Copy` como `Complex` no se nota, pero `String + &str` reutiliza el buffer del `String` izquierdo. Si querés sumar referencias, implementás `Add for &Complex`.
</details>

## Ejercicios

Consignas completas en [`src/exercises.rs`](src/exercises.rs).

| # | Nivel | Ejercicio | Practicás |
|---|---|---|---|
| 1 | ★ | `Surface` para seis figuras | `impl Trait for Type` (Guía 6) |
| 2 | ★ | `Named` | Métodos por defecto |
| 3 | ★★ | `CsStudent`, `greeting` | Supertraits y el bound que los usa |
| 4 | ★★ | `Display for Fraction` | Formato con `write!` |
| 5 | ★★ | `PartialEq`, `PartialOrd for Fraction` | Igualdad y orden semánticos (como `instance Eq` en Haskell) |
| 6 | ★★ | `Describe` para `i32`, `bool`, `Vec`, `Option` | Traits abiertos, orphan rule |
| 7 | ★★★ | `From`/`Into` entre `Celsius` y `Fahrenheit` | Conversiones, newtypes |
| 8 | ★★★ | `Add`, `Sub`, `Mul`, `Display for Complex` | Operadores, tipo asociado `Output` |
| 9 | ★★★ | `Iterator` para `Countdown` y `Fibonacci` | Tipo asociado `Item`, métodos por defecto |

## Cómo correr

```powershell
cd C:\Projects\leng-prog\rust
cargo test -p traits
cargo test -p traits --features solutions
```

## Para defender en un examen

- Un trait define **comportamiento**, no datos. Para compartir datos se usa composición: un struct dentro de otro.
- Métodos por defecto + métodos requeridos = mucha funcionalidad a cambio de poco código (`Iterator` es el ejemplo extremo).
- `derive` es estructural. Si la igualdad o el orden tienen otra semántica, se implementan a mano.
- Lo que sigue: usar traits como **restricciones** en genéricos (`T: Ord`) en el [tema 06](../06-generics-trait-bounds/README.md), y como **objetos** (`dyn Trait`) en el [tema 10](../10-dynamic-dispatch/README.md).
