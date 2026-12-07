//! # 06 · Generics y trait bounds
//!
//! Varias firmas vienen **sin bounds a propósito**. Cuando escribas el cuerpo,
//! el compilador te va a decir qué falta (por ejemplo, E0369: "binary operation
//! `>` cannot be applied to type `&T`"). Tu trabajo es agregar los bounds
//! **mínimos**: si pedís de más, alguna prueba no va a compilar.
#![allow(unused_variables, dead_code)]

use std::fmt::Display;
use std::ops::Add;

// ── Ejercicio 1 ★ ─────────────────────────────────────────────────────────
/// **Contar** (clase Rust-03). ¿Por qué esta función no necesita ningún bound?
pub fn count<T>(list: &[T]) -> usize {
    todo!()
}

/// El primer elemento, prestado. Tampoco necesita bounds.
pub fn first<T>(list: &[T]) -> Option<&T> {
    todo!()
}

// ── Ejercicio 2 ★ ─────────────────────────────────────────────────────────
/// **El mayor, prestado** (clase Rust-03, `wrong_max` corregido). Devolvé una
/// referencia al mayor (el primero ante empate) o `None` si está vacía.
///
/// Agregá el bound mínimo. Las pruebas lo usan con `i32`, `f64`, `&str`,
/// `String`, `char` y pares `(i32, i32)`. Si elegís `Ord`, ¿qué prueba deja
/// de compilar y por qué?
pub fn largest<T>(list: &[T]) -> Option<&T> {
    todo!()
}

// ── Ejercicio 3 ★ ─────────────────────────────────────────────────────────
/// **El mayor, por valor**. Igual que el anterior, pero devuelve una copia.
/// ¿Qué bound extra necesitás para sacar un `T` de un `&[T]`?
pub fn largest_copy<T>(list: &[T]) -> Option<T> {
    todo!()
}

// ── Ejercicio 4 ★★ ────────────────────────────────────────────────────────
/// ¿`x` está en la lista? Agregá el bound mínimo.
pub fn contains<T>(list: &[T], x: &T) -> bool {
    todo!()
}

/// ¿Cuántas veces aparece `x`?
pub fn count_occurrences<T>(list: &[T], x: &T) -> usize {
    todo!()
}

/// Elimina los repetidos **consecutivos** y devuelve un vector nuevo:
/// `[1, 1, 2, 2, 2, 1]` → `[1, 2, 1]`. Necesitás dos bounds.
pub fn dedup_consecutive<T>(list: &[T]) -> Vec<T> {
    todo!()
}

// ── Ejercicio 5 ★★ ────────────────────────────────────────────────────────
/// **Struct genérico con impls condicionales** (Guía 6, ejercicio 11:
/// "máximo de números y de pares ordenados con generics").
#[derive(Debug, Clone, PartialEq)]
pub struct Pair<T> {
    pub first: T,
    pub second: T,
}

// Repartí los métodos en bloques `impl` con los bounds mínimos que necesita
// cada uno: `new` y `swap` no necesitan ninguno, `largest` sí, `render` otro.
// Así `Pair<Vec<i32>>` existe y se puede invertir, aunque no tenga `largest`
// ni `render`.
impl<T> Pair<T> {
    pub fn new(first: T, second: T) -> Pair<T> {
        todo!()
    }

    /// Consume el par y lo devuelve invertido.
    pub fn swap(self) -> Pair<T> {
        todo!()
    }

    /// Copia del mayor de los dos (el primero ante empate).
    pub fn largest(&self) -> T {
        todo!()
    }

    /// `"(a, b)"` usando `Display` de cada componente.
    pub fn render(&self) -> String {
        todo!()
    }
}

// ── Ejercicio 6 ★★ ────────────────────────────────────────────────────────
/// Uní los elementos con `sep`: `join_display(&[1, 2, 3], " - ") == "1 - 2 - 3"`.
/// Escribí el bound con la sintaxis `where`.
pub fn join_display<T>(items: &[T], sep: &str) -> String {
    todo!()
}

/// Lo mismo para un único valor, con la sintaxis `impl Trait` en el argumento:
/// `shout(&42) == "42!"`, `shout(&"hola") == "hola!"`.
pub fn shout(item: &impl Display) -> String {
    todo!()
}

// ── Ejercicio 7 ★★ ────────────────────────────────────────────────────────
/// Moneda en centavos: un tipo **tuyo** que cumple los bounds de `sum_all`.
#[derive(Debug, Clone, Copy, Default, PartialEq)]
pub struct Money(pub u32);

impl Add for Money {
    type Output = Money;
    fn add(self, other: Money) -> Money {
        Money(self.0 + other.0)
    }
}

/// **Suma genérica.** Empezá desde `T::default()` y sumá con `+`.
/// Necesitás tres bounds; uno de ellos es `Add<Output = T>`: ¿qué significa
/// la parte `Output = T`? Las pruebas lo usan con `i32`, `f64`, `u8` y `Money`.
pub fn sum_all<T>(items: &[T]) -> T {
    todo!()
}

// ── Ejercicio 8 ★★★ ───────────────────────────────────────────────────────
/// Mínimo y máximo en **una sola pasada**: `[3, 1, 4, 1, 5]` → `Some((1, 5))`.
pub fn min_max<T>(items: &[T]) -> Option<(T, T)> {
    todo!()
}

// ── Ejercicio 9 ★★★ ───────────────────────────────────────────────────────
/// **Pila genérica** con métodos condicionales.
#[derive(Debug, Default)]
pub struct Stack<T> {
    items: Vec<T>,
}

impl<T> Stack<T> {
    pub fn new() -> Stack<T> {
        todo!()
    }
    pub fn push(&mut self, value: T) {
        todo!()
    }
    pub fn pop(&mut self) -> Option<T> {
        todo!()
    }
    pub fn peek(&self) -> Option<&T> {
        todo!()
    }
    pub fn len(&self) -> usize {
        todo!()
    }
    pub fn is_empty(&self) -> bool {
        todo!()
    }

    /// `"[1, 2, 3]"` de la base al tope. Movelo a un `impl` con el bound que
    /// corresponda.
    pub fn render(&self) -> String {
        todo!()
    }

    /// Referencia al mayor elemento. Movelo a un `impl` con el bound que
    /// corresponda.
    pub fn max(&self) -> Option<&T> {
        todo!()
    }
}

// ── Ejercicio 10 ★★★ ──────────────────────────────────────────────────────
/// Los `n` mayores en orden **descendente** (si hay menos de `n`, todos).
/// Pista: copiá a un `Vec`, ordená con `sort` y revertí. `sort` exige `Ord`,
/// así que esta función **no** puede aceptar `f64`.
pub fn top_n<T>(items: &[T], n: usize) -> Vec<T> {
    todo!()
}

// ── Ejercicio 11 ★★★ ──────────────────────────────────────────────────────
/// **Blanket impl**: implementá `Loud` para **todo** tipo que sea `Display`.
/// `"hola".loud() == "HOLA!"`, `42.loud() == "42!"`.
/// (La biblioteca estándar hace lo mismo: `impl<T: Display> ToString for T`.)
pub trait Loud {
    fn loud(&self) -> String;
}

impl<T> Loud for T {
    fn loud(&self) -> String {
        todo!()
    }
}

// ── Ejercicio 12 ★★★ ──────────────────────────────────────────────────────
/// **Closures como parámetros genéricos.** Devolvé el elemento cuya clave
/// (`key(elemento)`) es máxima, el primero ante empate.
///
/// El bound de `F` ya está: `F` es cualquier función o closure que recibe un
/// `&T` y devuelve un `K` (sin él, Rust no podría inferir el tipo del parámetro
/// del closure en las pruebas). Agregá el bound que le falta a `K`.
///
/// `largest_by_key(&["sol", "estrella", "mar"], |s| s.len()) == Some(&"estrella")`
pub fn largest_by_key<T, K, F>(items: &[T], key: F) -> Option<&T>
where
    F: Fn(&T) -> K,
{
    todo!()
}
