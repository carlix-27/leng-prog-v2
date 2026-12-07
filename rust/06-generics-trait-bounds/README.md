# 06 · Generics y trait bounds

> Clases [Rust-03](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/Rust-03-methods-and-traits.md) y [Rust-04](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/Rust-04-traits-collections.md) (generics, monomorfización, trait bounds, `where`, `impl Trait`) · [Guía 6](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/guide-6.md) (ejercicio 11)

## Qué tenés que dominar

- Escribir funciones, structs e `impl` genéricos.
- Deducir **qué bounds hacen falta** a partir de lo que hace el cuerpo, y pedir **sólo esos**.
- Las tres sintaxis (`<T: Ord>`, `where`, `impl Trait`) y cuándo conviene cada una.
- Monomorfización: qué genera el compilador y qué cuesta.
- Impls condicionales y *blanket impls*.

## Teoría

### 1. Genéricos

```rust
fn count<T>(list: &[T]) -> usize { list.len() }
count(&[1, 2, 3]);          // T = i32
count(&vec!["aa", "b"]);    // T = &str
```

`T` es un **parámetro de tipo**. Como `count` nunca *usa* un `T` (no lo compara, no lo imprime, no lo copia), no necesita saber nada de él.

### 2. Trait bounds: lo que el cuerpo necesita, la firma lo pide

```rust
fn wrong_max<T>(list: &[T]) -> &T {
    let mut max = &list[0];
    for item in list { if item > max { max = item } }   // E0369
    max
}
```

```
error[E0369]: binary operation `>` cannot be applied to type `&T`
help: consider restricting type parameter `T`: `: std::cmp::PartialOrd`
```

Dentro de una función genérica **sólo podés hacer con `T` lo que los bounds garantizan**. Sin bounds, `T` podría ser cualquier tipo, incluso uno sin orden. El bound es un **contrato con dos lados**:

- quien **implementa** puede usar `>` porque `T: PartialOrd`;
- quien **llama** sólo puede pasar tipos que implementen `PartialOrd`. Si no, E0277: `the trait bound X: PartialOrd is not satisfied`.

**Regla práctica**: por cada operación del cuerpo, buscá el trait que la habilita.

| Si el cuerpo hace… | Necesitás |
|---|---|
| `a > b`, `a < b` | `PartialOrd` (u `Ord` para orden total: `sort`, `max`, `BTreeMap`) |
| `a == b` | `PartialEq` (o `Eq`, para usar como clave de `HashMap` junto con `Hash`) |
| `println!("{}", x)`, `x.to_string()` | `Display` |
| `println!("{:?}", x)` | `Debug` |
| Sacar un `T` de un `&T` (`let x = *r;`) | `Copy` |
| `x.clone()` | `Clone` |
| `T::default()` | `Default` |
| `a + b` que devuelve `T` | `Add<Output = T>` |
| Usar `x` como clave de `HashMap` | `Eq + Hash` |
| Llamar a `f(x)` con `f: F` | `F: Fn(T) -> U` (o `FnMut`, `FnOnce`) |

### 3. Tres sintaxis equivalentes

```rust
fn max1<T: Ord>(list: &[T]) -> &T { … }                  // en línea

fn max2<T>(list: &[T]) -> &T where T: Ord { … }          // where: para bounds largos

fn example<T, U>(t: &T, u: &U) -> i32
where T: Ord + Clone,                                     // varios bounds con +
      U: Eq + Copy
{ 10 }

fn print_area(x: &impl Shape) { println!("{}", x.area()) } // impl Trait en el argumento
```

`fn f(x: &impl Shape)` es azúcar para `fn f<T: Shape>(x: &T)`. La diferencia aparece con dos parámetros:

```rust
fn same<T: Shape>(a: &T, b: &T)          // a y b del MISMO tipo
fn any(a: &impl Shape, b: &impl Shape)   // cada uno puede ser de un tipo distinto
```

### 4. Monomorfización

Rust, igual que C++, genera **una copia de la función por cada tipo concreto** con que se la usa:

```rust
largest(&[1, 2]);        // genera largest_i32
largest(&["a", "b"]);    // genera largest_str
```

- ✅ **Costo cero en ejecución**: cada copia está optimizada para su tipo (*inlining*, sin indirecciones).
- ❌ Binario más grande y compilación más lenta (*code bloat*).
- ❌ Una colección genérica es **homogénea**: `Vec<T>` tiene un único `T`. Para mezclar tipos hace falta `dyn Trait` (tema 10).

En cambio, **Java** usa *type erasure*: hay una sola versión del código, que trabaja con `Object`, y el despacho se hace en ejecución.

### 5. Structs genéricos e impls condicionales

```rust
struct Pair<T> { first: T, second: T }

impl<T> Pair<T> {                       // para todo T
    fn new(first: T, second: T) -> Self { Pair { first, second } }
}

impl<T: PartialOrd + Copy> Pair<T> {    // sólo si T cumple los bounds
    fn largest(&self) -> T { … }
}
```

`Pair<Vec<i32>>` existe y tiene `new`, pero **no** tiene `largest`, porque `Vec<i32>` no es `Copy`. Así se ofrecen métodos sólo donde tienen sentido, sin restringir el tipo entero.

### 6. Blanket impls

```rust
impl<T: Display> ToString for T { … }   // así está en la biblioteca estándar
```

Una sola implementación sirve para **todos** los tipos que cumplen el bound. Por eso cualquier `Display` tiene `.to_string()`.

### 7. Tipos asociados en bounds

```rust
fn sum_all<T>(items: &[T]) -> T where T: Copy + Default + Add<Output = T>
```

`Add` tiene un tipo asociado `Output` (el tipo del resultado de `+`). `Add<Output = T>` dice que sumar dos `T` da un `T`. Sin esa parte, `acc + x` sería de tipo `<T as Add>::Output` y no podría asignarse a `acc`.

### 8. Comparación con Haskell

| Rust | Haskell |
|---|---|
| `fn largest<T: PartialOrd>(xs: &[T]) -> Option<&T>` | `largest :: Ord a => [a] -> Maybe a` |
| `T: Display + Clone` | `(Show a, Eq a) =>` |
| `where T: …` | El contexto antes de `=>` |
| Monomorfización | GHC pasa *diccionarios* de instancias en ejecución, aunque puede especializar |
| Impl condicional | `instance Show a => Show (Tree a)` |

## Errores típicos

| Error | Mensaje | Qué hacer |
|---|---|---|
| E0369 | `binary operation > cannot be applied to type &T` | Agregar `PartialOrd` |
| E0599 | `the method clone exists … but its trait bounds were not satisfied` | Agregar el bound del trait del método |
| E0277 | `the trait bound f64: Ord is not satisfied` | Bajar el bound a `PartialOrd`, o no usar ese tipo |
| E0507 | `cannot move out of *x which is behind a shared reference` | `T: Copy` (o `Clone` y `.clone()`), o devolver `&T` |
| E0282 | `type annotations needed` | Turbofish: `largest::<i32>(&[])` |

## Preguntas de teoría

**1.** ¿Por qué `fn count<T>(list: &[T]) -> usize` no necesita ningún bound?

<details><summary>Respuesta</summary>

Porque sólo recorre la lista y cuenta. Nunca compara, copia ni imprime un `T`. Los bounds se piden en función de lo que el cuerpo **hace** con los valores.
</details>

**2.** La clase corrige `wrong_max` con `T: Ord`. ¿Es el bound mínimo? ¿Qué cambia si usás `PartialOrd`?

<details><summary>Respuesta</summary>

No: `>` sólo requiere `PartialOrd`. Con `Ord`, la función no acepta `f64` ni `f32`, que no tienen orden total por `NaN`. Con `PartialOrd`, sí. Pedir el bound mínimo hace la función más reutilizable.
</details>

**3.** `largest` devuelve `Option<&T>` y `largest_copy` devuelve `Option<T>`. ¿Por qué la segunda necesita `Copy`? ¿Qué alternativas hay?

<details><summary>Respuesta</summary>

Desde un `&[T]` sólo tenés referencias. Devolver un `T` por valor implica sacarlo del slice prestado, y eso no se puede (E0507) salvo copiándolo. Alternativas: `T: Clone` y `.clone()` (sirve para `String`, pero cuesta), o devolver `&T` (no copia nada).
</details>

**4.** (Guía 6, ejercicio 11) Hay que encontrar el máximo de una lista de números y de pares, con p1 > p2 si x1 > x2, o si x1 == x2 e y1 > y2. ¿Hace falta escribir dos funciones?

<details><summary>Respuesta</summary>

No. Las tuplas implementan `PartialOrd` en forma **lexicográfica**, que es exactamente la regla del enunciado. Con `largest<T: PartialOrd>` alcanza: `largest(&[(1, 2), (1, 5), (0, 9)]) == Some(&(1, 5))`. Si el par fuera un struct propio, alcanzaría con `#[derive(PartialOrd, PartialEq)]`, que compara los campos en el orden en que están declarados.
</details>

**5.** ¿Qué diferencia hay entre `fn f(a: &impl Shape, b: &impl Shape)` y `fn f<T: Shape>(a: &T, b: &T)`?

<details><summary>Respuesta</summary>

En la primera, `a` y `b` pueden ser de tipos distintos (dos parámetros de tipo anónimos). En la segunda, deben ser del **mismo** `T`. Además, con un parámetro con nombre podés usar turbofish (`f::<Circle>`) y repetir `T` en el retorno.
</details>

**6.** ¿Qué código genera el compilador para `largest(&[1, 2])` y `largest(&["a"])`? ¿Ventajas y desventajas?

<details><summary>Respuesta</summary>

Dos funciones concretas, una para `i32` y otra para `&str` (monomorfización). La ventaja es que no hay costo en ejecución: es como si las hubieras escrito a mano. Las desventajas son un binario más grande, compilación más lenta y colecciones homogéneas.
</details>

**7.** En `impl<T: Display> Pair<T> { fn render(&self) … }`, ¿se puede crear un `Pair<Vec<i32>>`? ¿Y llamar a `render` sobre él?

<details><summary>Respuesta</summary>

Se puede crear, porque `struct Pair<T>` no tiene bounds. Pero `render` no existe para ese tipo (E0599, *trait bounds were not satisfied*), porque `Vec<i32>` no implementa `Display`. Por eso conviene poner los bounds en los `impl` y no en el `struct`.
</details>

**8.** ¿Por qué `top_n` no puede aceptar `f64` y `largest` sí?

<details><summary>Respuesta</summary>

`top_n` usa `slice::sort`, que exige `Ord` (orden total). `largest` sólo usa `>`, que necesita `PartialOrd`. Para ordenar `f64`: `v.sort_by(|a, b| a.partial_cmp(b).unwrap())` o `v.sort_by(f64::total_cmp)`.
</details>

## Ejercicios

Consignas completas en [`src/exercises.rs`](src/exercises.rs). En muchas firmas **faltan los bounds a propósito**: el compilador te va a decir cuáles necesitás.

| # | Nivel | Ejercicio | Practicás |
|---|---|---|---|
| 1 | ★ | `count`, `first` | Genéricos sin bounds |
| 2 | ★ | `largest` | El bound mínimo (`PartialOrd`, no `Ord`) |
| 3 | ★ | `largest_copy` | `Copy` para devolver por valor |
| 4 | ★★ | `contains`, `count_occurrences`, `dedup_consecutive` | `PartialEq`, `Clone` |
| 5 | ★★ | `Pair<T>` | Struct genérico, impls condicionales (Guía 6, ej. 11) |
| 6 | ★★ | `join_display`, `shout` | `where` contra `impl Trait` |
| 7 | ★★ | `sum_all` con `Money` | `Add<Output = T>`, `Default`, tipos propios |
| 8 | ★★★ | `min_max` | Varios bounds, una sola pasada |
| 9 | ★★★ | `Stack<T>` | Métodos condicionales en una estructura real |
| 10 | ★★★ | `top_n` | `Ord` contra `PartialOrd` |
| 11 | ★★★ | `Loud` | *Blanket impl* |
| 12 | ★★★ | `largest_by_key` | Closures como genéricos (`F: Fn(&T) -> K`) |

## Cómo correr

```powershell
cd C:\Projects\leng-prog\rust
cargo test -p generics-trait-bounds
cargo test -p generics-trait-bounds ej5
cargo test -p generics-trait-bounds --features solutions
```

## Para defender en un examen

- *"¿Qué bound pongo?"* Recorré el cuerpo operación por operación y pedí el trait **mínimo** de cada una.
- *"¿Bounds en el struct o en el impl?"* En el `impl`: así el tipo sigue siendo usable con cualquier `T`.
- *"¿Generics o `dyn`?"* Generics (estático) cuando el tipo se conoce en compilación y querés rendimiento. `dyn` (dinámico) cuando necesitás mezclar tipos distintos en tiempo de ejecución. Ver el [tema 10](../10-dynamic-dispatch/README.md).
