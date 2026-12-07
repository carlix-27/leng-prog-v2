//! # 05 · Traits
//!
//! Vas a **definir** traits propios e **implementar** traits de la biblioteca
//! estándar (`Display`, `PartialEq`, `PartialOrd`, `From`, `Add`, `Iterator`).
//! Los bloques `impl` ya están escritos para que todo compile desde el
//! principio: completá los cuerpos con `todo!()`.
#![allow(unused_variables, dead_code)]

use std::fmt;
use std::ops::{Add, Mul, Sub};

// ── Ejercicio 1 ★ ─────────────────────────────────────────────────────────
/// **Superficie** (Guía 6, ejercicios 4 y 5). Usá `PI = 3.1416`, como pide la guía.
pub const PI: f32 = 3.1416;

pub trait Surface {
    fn surface(&self) -> f32;
}

pub struct Rectangle { pub base: f32, pub height: f32 }
pub struct Square { pub side: f32 }
pub struct Circle { pub radius: f32 }
/// Radios mayor y menor: superficie π·a·b.
pub struct Ellipse { pub major: f32, pub minor: f32 }
pub struct Triangle { pub base: f32, pub height: f32 }
/// Diagonales mayor y menor: superficie D·d/2.
pub struct Rhombus { pub major: f32, pub minor: f32 }

impl Surface for Rectangle {
    fn surface(&self) -> f32 { todo!() }
}
impl Surface for Square {
    fn surface(&self) -> f32 { todo!() }
}
impl Surface for Circle {
    fn surface(&self) -> f32 { todo!() }
}
impl Surface for Ellipse {
    fn surface(&self) -> f32 { todo!() }
}
impl Surface for Triangle {
    fn surface(&self) -> f32 { todo!() }
}
impl Surface for Rhombus {
    fn surface(&self) -> f32 { todo!() }
}

// ── Ejercicio 2 ★ ─────────────────────────────────────────────────────────
/// **Nombres** (clase Rust-03). `full_name` tiene una implementación por
/// defecto: escribila una sola vez acá, en el trait (`"Nombre Apellido"`).
pub trait Named {
    fn first_name(&self) -> &str;
    fn last_name(&self) -> &str;
    fn full_name(&self) -> String {
        todo!()
    }
}

/// Struct tupla: (nombre, apellido).
pub struct Person(pub String, pub String);

pub struct Student {
    pub name: String,
    pub last_name: String,
    pub university: String,
}

// No redefinas `full_name` en estos impl: se hereda la versión por defecto.
impl Named for Person {
    fn first_name(&self) -> &str { todo!() }
    fn last_name(&self) -> &str { todo!() }
}
impl Named for Student {
    fn first_name(&self) -> &str { todo!() }
    fn last_name(&self) -> &str { todo!() }
}

// ── Ejercicio 3 ★★ ────────────────────────────────────────────────────────
/// **Supertraits** (clase Rust-03, "Trait Inheritance").
pub trait HasName {
    fn name(&self) -> String;
}

/// Todo `Enrolled` tiene que ser también `HasName`.
pub trait Enrolled: HasName {
    fn university(&self) -> String;
}

pub trait Programmer {
    fn fav_language(&self) -> String;
}

/// Requiere ambos supertraits.
pub trait CsStudent: Programmer + Enrolled {
    fn git_username(&self) -> String;
}

/// Armá el saludo usando métodos de los cuatro traits:
/// `"Soy Ada, estudio en Austral, programo en Rust y mi usuario es ada99"`.
/// Gracias al supertrait, con `T: CsStudent` alcanza para llamarlos a todos.
pub fn greeting<T: CsStudent>(student: &T) -> String {
    todo!()
}

/// Ada: nombre "Ada", universidad "Austral", lenguaje "Rust", usuario "ada99".
pub struct Ada;

impl HasName for Ada {
    fn name(&self) -> String { todo!() }
}
impl Enrolled for Ada {
    fn university(&self) -> String { todo!() }
}
impl Programmer for Ada {
    fn fav_language(&self) -> String { todo!() }
}
impl CsStudent for Ada {
    fn git_username(&self) -> String { todo!() }
}
// Experimento: comentá `impl Programmer for Ada` y leé el error del compilador.

// ── Ejercicio 4 ★★ ────────────────────────────────────────────────────────
/// Fracción con denominador positivo. No se normaliza: 2/4 se guarda tal cual.
#[derive(Debug, Clone, Copy)]
pub struct Fraction {
    pub num: i64,
    pub den: i64,
}

/// **`Display`**: `Fraction { num: 3, den: 4 }` se muestra como `"3/4"`, y con
/// denominador 1 sólo el numerador: `"5"`.
impl fmt::Display for Fraction {
    fn fmt(&self, f: &mut fmt::Formatter) -> fmt::Result {
        todo!() // Pista: write!(f, "{}/{}", ...)
    }
}

// ── Ejercicio 5 ★★ ────────────────────────────────────────────────────────
/// **Igualdad y orden a mano**, como `instance Eq Fraction` e `instance Ord
/// Fraction` en la clase de Haskell: a/b == c/d si a·d == c·b.
/// Así 1/2 == 2/4 aunque los campos sean distintos (un `derive` diría que no).
impl PartialEq for Fraction {
    fn eq(&self, other: &Fraction) -> bool {
        todo!()
    }
}

/// a/b < c/d si a·d < c·b (los denominadores son positivos).
/// Pista: `x.partial_cmp(&y)` con `x` e `y` enteros devuelve `Some(Ordering)`.
impl PartialOrd for Fraction {
    fn partial_cmp(&self, other: &Fraction) -> Option<std::cmp::Ordering> {
        todo!()
    }
}

// ── Ejercicio 6 ★★ ────────────────────────────────────────────────────────
/// **Traits abiertos**: un trait propio implementado para tipos que no son tuyos.
pub trait Describe {
    fn describe(&self) -> String;
}

/// "negativo", "cero" o "positivo".
impl Describe for i32 {
    fn describe(&self) -> String { todo!() }
}
/// "verdadero" o "falso".
impl Describe for bool {
    fn describe(&self) -> String { todo!() }
}
/// "lista vacia" o "lista de N elementos".
impl Describe for Vec<i32> {
    fn describe(&self) -> String { todo!() }
}
/// "nada" o "algo: <descripción del i32>", por ejemplo "algo: positivo".
/// Reutilizá la implementación de `i32`.
impl Describe for Option<i32> {
    fn describe(&self) -> String { todo!() }
}

// ── Ejercicio 7 ★★★ ───────────────────────────────────────────────────────
/// **Conversiones con `From`/`Into`** y el patrón *newtype*.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Celsius(pub f64);

#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Fahrenheit(pub f64);

/// F = C · 9/5 + 32.
impl From<Celsius> for Fahrenheit {
    fn from(c: Celsius) -> Fahrenheit { todo!() }
}
impl From<Fahrenheit> for Celsius {
    fn from(f: Fahrenheit) -> Celsius { todo!() }
}

/// Fiebre: 38 °C o más. Convertí con `.into()`: como existe `From<Fahrenheit>
/// for Celsius`, la biblioteca estándar te da `Into<Celsius> for Fahrenheit`.
pub fn is_fever(t: Fahrenheit) -> bool {
    todo!()
}

// ── Ejercicio 8 ★★★ ───────────────────────────────────────────────────────
/// **Sobrecarga de operadores**: en Rust, `a + b` es azúcar para `Add::add(a, b)`.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Complex {
    pub re: f64,
    pub im: f64,
}

impl Add for Complex {
    type Output = Complex;
    fn add(self, other: Complex) -> Complex { todo!() }
}
impl Sub for Complex {
    type Output = Complex;
    fn sub(self, other: Complex) -> Complex { todo!() }
}
/// (a+bi)(c+di) = (ac − bd) + (ad + bc)i
impl Mul for Complex {
    type Output = Complex;
    fn mul(self, other: Complex) -> Complex { todo!() }
}
/// `"3+4i"`, `"3-4i"`, `"0+1i"`.
impl fmt::Display for Complex {
    fn fmt(&self, f: &mut fmt::Formatter) -> fmt::Result { todo!() }
}

// ── Ejercicio 9 ★★★ ───────────────────────────────────────────────────────
/// **Implementar `Iterator`**: alcanza con definir `next`, y a cambio obtenés
/// más de 70 métodos por defecto (`take`, `map`, `filter`, `sum`, `collect`…).
pub struct Countdown {
    pub current: u32,
}

/// Devuelve current, current−1, …, 1 y después `None`:
/// `Countdown { current: 3 }` produce 3, 2, 1.
impl Iterator for Countdown {
    type Item = u32;
    fn next(&mut self) -> Option<u32> { todo!() }
}

/// Iterador infinito de Fibonacci: 0, 1, 1, 2, 3, 5, …
pub struct Fibonacci {
    a: u64,
    b: u64,
}

pub fn fibonacci() -> Fibonacci {
    Fibonacci { a: 0, b: 1 }
}

/// Nunca devuelve `None`.
impl Iterator for Fibonacci {
    type Item = u64;
    fn next(&mut self) -> Option<u64> { todo!() }
}

/// Suma de los términos pares de Fibonacci menores que `limit`. Resolvelo
/// **sólo** con métodos por defecto: `take_while`, `filter` y `sum`.
pub fn even_fib_sum(limit: u64) -> u64 {
    todo!()
}
