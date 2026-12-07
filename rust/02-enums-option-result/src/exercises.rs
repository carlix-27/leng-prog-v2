//! # 02 · Enums, Option y Result
//!
//! Reemplazá cada `todo!()`. `cargo test -p enums-option-result ej5` corre sólo el 5.
#![allow(unused_variables, dead_code)]

// ── Ejercicio 1 ★ ─────────────────────────────────────────────────────────
/// **Semáforo** (clase Rust-01).
#[derive(Debug, Clone, Copy, PartialEq)]
pub enum TrafficLight {
    Red,
    Yellow,
    Green,
}

/// Devolvé la luz que sigue: Rojo → Verde → Amarillo → Rojo.
pub fn next_light(light: TrafficLight) -> TrafficLight {
    todo!()
}

/// Devolvé la acción: `"Stop"` en rojo, `"Wait"` en amarillo y `"Go"` en verde.
/// Usá `match`. ¿Qué pasa si comentás uno de los brazos?
pub fn action(light: TrafficLight) -> &'static str {
    todo!()
}

// ── Ejercicio 2 ★ ─────────────────────────────────────────────────────────
/// **División segura** (clase Rust-01). Si `b == 0.0` devolvé
/// `Err("division por cero".to_string())`; si no, `Ok(a / b)`.
pub fn safe_divide(a: f64, b: f64) -> Result<f64, String> {
    todo!()
}

// ── Ejercicio 3 ★ ─────────────────────────────────────────────────────────
/// **Tres formas de manejar un `Option`.**
///
/// Con `match`: `Some(5)` → `"valor: 5"`, `None` → `"sin valor"`.
pub fn describe_option(o: Option<i32>) -> String {
    todo!()
}

/// **Sin** `match` ni `if let`: usá `map` y `unwrap_or`.
/// `Some(4)` → `8`, `None` → `0`.
pub fn double_or_zero(o: Option<i32>) -> i32 {
    todo!()
}

/// Sumá dos opcionales: sólo hay resultado si ambos tienen valor.
/// Pista: `match (a, b) { (Some(x), Some(y)) => ..., _ => ... }`.
pub fn add_options(a: Option<i32>, b: Option<i32>) -> Option<i32> {
    todo!()
}

// ── Ejercicio 4 ★★ ────────────────────────────────────────────────────────
/// **Raíces reales con `Option`** (clase Rust-01) de `ax² + bx + c = 0`, `a > 0`.
///
/// Si Δ = b² − 4ac es negativo no hay raíces reales: `None`. Si no, devolvé
/// `Some((x1, x2))` con `x1 = (-b - √Δ) / 2a` y `x2 = (-b + √Δ) / 2a`
/// (con Δ = 0, ambas coinciden).
///
/// `solve_quadratic_real(1.0, -3.0, 2.0) == Some((1.0, 2.0))`
pub fn solve_quadratic_real(a: f64, b: f64, c: f64) -> Option<(f64, f64)> {
    todo!()
}

// ── Ejercicio 5 ★★ ────────────────────────────────────────────────────────
/// Número complejo como *tuple struct*: `Complex(real, imaginaria)`.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Complex(pub f64, pub f64);

/// Los tres casos posibles de una cuadrática.
#[derive(Debug, Clone, Copy, PartialEq)]
pub enum QuadraticResult {
    Reals(f64, f64),             // Δ > 0
    Single(f64),                 // Δ = 0
    Complexes(Complex, Complex), // Δ < 0
}

/// **Cuadrática completa** (clase Rust-01 y Guía 4), con `a > 0`.
///
/// - Δ > 0 → `Reals(x1, x2)` con el mismo orden que el ejercicio 4.
/// - Δ = 0 → `Single(-b / 2a)`.
/// - Δ < 0 → `Complexes(Complex(re, -im), Complex(re, im))`, con
///   `re = -b / 2a` e `im = √(-Δ) / 2a`.
///
/// `solve_quadratic(1.0, 2.0, 5.0) == Complexes(Complex(-1.0, -2.0), Complex(-1.0, 2.0))`
pub fn solve_quadratic(a: f64, b: f64, c: f64) -> QuadraticResult {
    todo!()
}

// ── Ejercicio 6 ★★ ────────────────────────────────────────────────────────
#[derive(Debug, PartialEq)]
pub enum FactorialError {
    Negative,
    Overflow,
}

/// **Factorial que no explota** (Guía 4). Con `n < 0` devolvé
/// `Err(FactorialError::Negative)`. Si el resultado no entra en `u64`, devolvé
/// `Err(FactorialError::Overflow)` (21! ya no entra).
/// Pista: `acc.checked_mul(i)` devuelve `Option<u64>`: `None` si hay overflow.
pub fn checked_factorial(n: i64) -> Result<u64, FactorialError> {
    todo!()
}

// ── Ejercicio 7 ★★ ────────────────────────────────────────────────────────
/// **Inverso multiplicativo modular** (Guía 4). Es el `q` en `1..z` tal que
/// `(n * q) % z == 1`. Sólo existe si mcd(n, z) = 1; si no existe, `None`.
///
/// `mod_inverse(5, 7) == Some(3)` porque 5·3 = 15 y 15 mod 7 = 1.
/// `mod_inverse(2, 8) == None`.
pub fn mod_inverse(n: u64, z: u64) -> Option<u64> {
    todo!()
}

// ── Ejercicio 8 ★★ ────────────────────────────────────────────────────────
/// **Búsqueda binaria** (Guía 4) sobre un slice ordenado en forma creciente.
/// Devolvé el índice de la **primera** aparición de `target` o `None`.
/// (La guía pide −1 si no está; `Option` expresa lo mismo en el tipo.)
///
/// `binary_search(&[1, 3, 3, 3, 9], 3) == Some(1)`
/// Ojo: con índices `usize`, `mid - 1` puede hacer overflow si `mid == 0`.
pub fn binary_search(sorted: &[i32], target: i32) -> Option<usize> {
    todo!()
}

// ── Ejercicio 9 ★★★ ───────────────────────────────────────────────────────
/// Una instancia de evaluación: nota original y, si la desaprobó, la nota del
/// recuperatorio (si se presentó). Si `grade >= 4`, `retake` es `None`.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Evaluation {
    pub grade: u8,
    pub retake: Option<u8>,
}

#[derive(Debug, PartialEq)]
pub enum CourseStatus {
    /// Promoción, con la nota final.
    Promoted(u8),
    /// Aprobó la cursada pero rinde final.
    FinalExam,
    /// Tiene que recursar.
    RetakeCourse,
}

/// **Universidad de Fraile Muerto** (Guía 4). Se aprueba con 4 o más.
///
/// - Hay **un solo** recuperatorio en toda la cursada: si dos o más notas
///   originales son menores que 4, recursa.
/// - Si una sola nota original es menor que 4 y el recuperatorio falta o es
///   menor que 4, recursa. Si lo aprobó, rinde final.
/// - Sin recuperatorios y con las tres notas `>= 8`: promoción con el promedio
///   redondeado hacia arriba (8, 10, 8 → 9).
/// - En cualquier otro caso, rinde final.
///
/// Pista: el redondeo hacia arriba de `suma / n` con enteros es `(suma + n - 1) / n`.
pub fn course_status(evals: [Evaluation; 3]) -> CourseStatus {
    todo!()
}

/// **Nota final.** `exam` es la nota del final, o `None` si estuvo ausente.
///
/// - Si promocionó, devolvé su nota de promoción sin mirar `exam`.
/// - Si recursa, o rinde final y estuvo ausente, devolvé `None`.
/// - Si rinde final y sacó menos de 4, la nota final es la del examen.
/// - Si aprobó el final, promediá el examen con las notas **aprobadas** de cada
///   instancia (la del recuperatorio si lo usó) y redondeá hacia arriba:
///   4, 4, 4 y final 9 → 21 / 4 = 5,25 → 6.
pub fn final_grade(evals: [Evaluation; 3], exam: Option<u8>) -> Option<u8> {
    todo!()
}

// ── Ejercicio 10 ★★★ ──────────────────────────────────────────────────────
#[derive(Debug, Clone, Copy, PartialEq)]
pub enum Command {
    Push(i32),
    Pop,
    Add,
    Mul,
}

#[derive(Debug, PartialEq)]
pub enum ParseError {
    Empty,
    UnknownCommand(String),
    MissingArgument,
    InvalidNumber(String),
    TooManyArguments,
}

/// **Parsear un comando** de una calculadora de pila.
///
/// | Entrada | Resultado |
/// |---|---|
/// | `"push 5"`, `"  push   -3 "` | `Ok(Push(5))`, `Ok(Push(-3))` |
/// | `"pop"`, `"add"`, `"mul"` | `Ok(Pop)`, `Ok(Add)`, `Ok(Mul)` |
/// | `""`, `"   "` | `Err(Empty)` |
/// | `"jump"` | `Err(UnknownCommand("jump"))` |
/// | `"push"` | `Err(MissingArgument)` |
/// | `"push x"` | `Err(InvalidNumber("x"))` |
/// | `"push 1 2"`, `"pop 3"` | `Err(TooManyArguments)` |
///
/// Pistas: `line.split_whitespace()` da un iterador de palabras y `.next()`
/// devuelve `Option<&str>`. `"42".parse::<i32>()` devuelve un `Result`.
pub fn parse_command(line: &str) -> Result<Command, ParseError> {
    todo!()
}
