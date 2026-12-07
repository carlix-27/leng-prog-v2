//! # 01 · Fundamentos
//!
//! Reemplazá cada `todo!()` por tu implementación. Corré las pruebas con
//! `cargo test -p basics` o sólo un ejercicio con `cargo test -p basics ej3`.
#![allow(unused_variables, dead_code)]

// ── Ejercicio 1 ★ ─────────────────────────────────────────────────────────
/// **Año bisiesto** (Guía 4).
///
/// Un año divisible por 4 es bisiesto, salvo los fines de siglo (divisibles por
/// 100), salvo a su vez los divisibles por 400.
///
/// ```text
/// is_leap_year(2016) -> true     is_leap_year(1900) -> false
/// is_leap_year(2000) -> true     is_leap_year(2023) -> false
/// ```
/// Resolvelo con una sola expresión booleana, sin `if` ni `return`.
pub fn is_leap_year(year: u32) -> bool {
    todo!()
}

// ── Ejercicio 2 ★ ─────────────────────────────────────────────────────────
/// **Cubo** (clase Rust-01). Devolvé x³.
pub fn cube(x: f64) -> f64 {
    todo!()
}

/// **Hipotenusa** (clase Rust-01). Devolvé √(a² + b²).
/// Pista: `sqrt` es un método: `(a * a + b * b).sqrt()`.
pub fn hypotenuse(a: f64, b: f64) -> f64 {
    todo!()
}

// ── Ejercicio 3 ★ ─────────────────────────────────────────────────────────
/// **Factorial recursivo** (Guía 4). `factorial(0) == 1`, `factorial(5) == 120`.
/// Usá `if` como expresión: la función no necesita `return`.
pub fn factorial(n: u64) -> u64 {
    todo!()
}

/// **Factorial iterativo**: el mismo resultado con un `for` sobre un rango y
/// una variable `mut` acumuladora. ¿El rango tiene que ser `2..n` o `2..=n`?
pub fn factorial_iter(n: u64) -> u64 {
    todo!()
}

// ── Ejercicio 4 ★★ ────────────────────────────────────────────────────────
/// **Primalidad** (Guía 4). Un número es primo si es mayor que 1 y sólo es
/// divisible por 1 y por sí mismo. Alcanza con probar divisores `d` mientras
/// `d * d <= n`.
pub fn is_prime(n: u64) -> bool {
    todo!()
}

/// Cantidad de primos entre 0 y `limit`, ambos incluidos. Reutilizá `is_prime`.
/// Entre 0 y 100 hay 25.
pub fn count_primes_up_to(limit: u64) -> u32 {
    todo!()
}

// ── Ejercicio 5 ★★ ────────────────────────────────────────────────────────
/// **Suma de dígitos** (Guía 4). `digit_sum(4122) == 9` porque 4+1+2+2 = 9.
/// Usá `% 10` y `/ 10` en un `while`; para eso el parámetro tiene que poder
/// cambiar (`let mut n = n;` es *shadowing*, no mutación del argumento).
pub fn digit_sum(n: u64) -> u64 {
    todo!()
}

// ── Ejercicio 6 ★★ ────────────────────────────────────────────────────────
/// **Máximo común divisor por restas** (Guía 4), con `a > 0` y `b > 0`:
/// - si `a == b`, devolvé `a`;
/// - si `a > b`, devolvé el mcd de `a - b` y `b`;
/// - si no, devolvé el mcd de `a` y `b - a`.
pub fn gcd(a: u64, b: u64) -> u64 {
    todo!()
}

/// La versión con resto: `mcd(a, 0) = a` y `mcd(a, b) = mcd(b, a % b)`.
/// Acá `a` o `b` pueden valer 0. ¿Por qué esta versión hace muchos menos pasos?
pub fn gcd_fast(a: u64, b: u64) -> u64 {
    todo!()
}

// ── Ejercicio 7 ★★ ────────────────────────────────────────────────────────
/// **Promedio de una tupla** (Guía 4). El promedio de `(1, 3, 4, 6)` es `3.5`, no
/// `3`: convertí con `as f64` *antes* de dividir.
pub fn average(t: (i32, i32, i32, i32)) -> f64 {
    todo!()
}

/// **Desviación estándar poblacional** (Guía 4): la raíz cuadrada del promedio
/// de los cuadrados de (elemento − promedio). Reutilizá `average`.
/// Para `(1, 3, 4, 6)` da √3.25 ≈ 1.80278.
/// Pista: desestructurá la tupla con `let (a, b, c, d) = t;`.
pub fn std_dev(t: (i32, i32, i32, i32)) -> f64 {
    todo!()
}

// ── Ejercicio 8 ★★ ────────────────────────────────────────────────────────
/// **Fibonacci con `loop`**: F(0) = 0, F(1) = 1, F(n) = F(n-1) + F(n-2).
/// Resolvelo con `loop` y `break valor` (el `loop` es una expresión que devuelve
/// lo que le pases a `break`). Podés suponer `n <= 92` para que entre en `u64`.
pub fn fibonacci(n: u32) -> u64 {
    todo!()
}

// ── Ejercicio 9 ★★★ ───────────────────────────────────────────────────────
/// **Merge de dos arreglos ordenados** (Guía 4, con arreglos en lugar de tuplas).
///
/// ```text
/// merge_sorted([1, 3, 4, 7], [1, 2, 2, 8, 11, 14])
///     -> [1, 1, 2, 2, 3, 4, 7, 8, 11, 14]
/// ```
/// No ordenes el resultado al final: recorré ambos arreglos con dos índices.
/// Pista: `let mut out = [0; 10];` crea un arreglo de 10 ceros.
pub fn merge_sorted(a: [i32; 4], b: [i32; 6]) -> [i32; 10] {
    todo!()
}

// ── Ejercicio 10 ★★★ ──────────────────────────────────────────────────────
/// **Pasos de Collatz**. Desde `n >= 1`, si es par pasa a `n / 2` y si es impar a
/// `3n + 1`, hasta llegar a 1. Devolvé cuántos pasos hacen falta:
/// `collatz_steps(1) == 0`, `collatz_steps(6) == 8` (6 3 10 5 16 8 4 2 1).
/// Usá `if` como expresión para calcular el siguiente valor.
pub fn collatz_steps(n: u64) -> u32 {
    todo!()
}

/// Entre los números de `1` a `limit - 1`, devolvé `(n, pasos)` del que más pasos
/// necesita. Ante empate, el menor `n`. Para `limit = 10` da `(9, 19)`.
pub fn longest_collatz_below(limit: u64) -> (u64, u32) {
    todo!()
}
