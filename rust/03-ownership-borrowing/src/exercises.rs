//! # 03 · Ownership y borrowing
//!
//! En este tema importa tanto **que funcione** como **la firma**: quién es dueño
//! de cada valor y quién sólo lo toma prestado. No uses `.clone()` salvo donde
//! la consigna lo pida.
#![allow(unused_variables, dead_code)]

// ── Ejercicio 1 ★ ─────────────────────────────────────────────────────────
/// **Swap por referencia** (clase Rust-02). Intercambiá los valores apuntados.
/// ¿Por qué `fn swap(mut a: i32, mut b: i32)` no sirve?
pub fn swap(a: &mut i32, b: &mut i32) {
    todo!()
}

// ── Ejercicio 2 ★ ─────────────────────────────────────────────────────────
/// Sumale 10 al entero apuntado (clase Rust-02).
pub fn inc10(n: &mut i32) {
    todo!()
}

/// Contá las vocales (a, e, i, o, u, en minúscula o mayúscula) **sin** tomar
/// ownership del texto. Pista: `for c in s.chars()`.
pub fn count_vowels(s: &str) -> usize {
    todo!()
}

// ── Ejercicio 3 ★ ─────────────────────────────────────────────────────────
/// Agregale `suffix` al final de `s`, **modificándolo** (no devuelve nada).
pub fn add_suffix(s: &mut String, suffix: &str) {
    todo!()
}

/// Devolvé un `String` **nuevo** con `s` seguido de `suffix`; `s` no cambia.
pub fn with_suffix(s: &str, suffix: &str) -> String {
    todo!()
}

// ── Ejercicio 4 ★★ ────────────────────────────────────────────────────────
/// **Tomar y devolver ownership** (Guía 5, programa 7). Recibís el `String` por
/// valor: devolvé el mismo texto en mayúsculas con un `!` al final.
/// `shout("hola".to_string()) == "HOLA!"`.
/// ¿Qué pasa con la variable de quien llama después de la llamada?
pub fn shout(s: String) -> String {
    todo!()
}

// ── Ejercicio 5 ★★ ────────────────────────────────────────────────────────
/// **Movimientos desde una tupla** (Guía 5, programas 11 y 12). Devolvé los
/// componentes en orden inverso **sin clonar**: los `String` se mueven.
pub fn swap_pair(pair: (String, String)) -> (String, String) {
    todo!()
}

// ── Ejercicio 6 ★★ ────────────────────────────────────────────────────────
/// Duplicá **en el lugar** cada elemento del vector (clase Rust-04, iteración
/// mutable). Pista: `for x in v.iter_mut() { *x ... }`.
pub fn double_all(v: &mut Vec<i32>) {
    todo!()
}

/// Devolvé un vector **nuevo** con los elementos duplicados. El original queda
/// igual. ¿Por qué el parámetro es `&[i32]` y no `&Vec<i32>`?
pub fn doubled(v: &[i32]) -> Vec<i32> {
    todo!()
}

// ── Ejercicio 7 ★★ ────────────────────────────────────────────────────────
/// **Mover vs. clonar.** Pasá todos los `String` de `src` al final de `dest`.
/// `src` se recibe por valor, así que podés **moverlos** sin copiar texto.
pub fn append_moved(dest: &mut Vec<String>, src: Vec<String>) {
    todo!()
}

/// Lo mismo, pero `src` está prestado: no podés moverlos, tenés que clonarlos.
pub fn append_cloned(dest: &mut Vec<String>, src: &[String]) {
    todo!()
}

// ── Ejercicio 8 ★★ ────────────────────────────────────────────────────────
/// Consumí `names` y devolvé los nombres sin repetidos, conservando la primera
/// aparición y el orden. **Sin clonar**: cada `String` se mueve al resultado o
/// se descarta. Pista: `for name in names` recorre por valor;
/// `out.contains(&name)` sólo presta.
pub fn dedup_owned(names: Vec<String>) -> Vec<String> {
    todo!()
}

// ── Ejercicio 9 ★★★ ───────────────────────────────────────────────────────
#[derive(Debug, Clone, PartialEq)]
pub struct Wallet {
    pub owner: String,
    pub balance: u32,
}

/// **Transferencia**: pasá `amount` de `from` a `to`. Si no alcanza el saldo,
/// devolvé `Err(format!("saldo insuficiente: {}", from.owner))` sin modificar
/// nada.
///
/// Después, pensá: ¿compila `transfer(&mut w, &mut w, 5)`? ¿Por qué esa regla
/// evita un bug?
pub fn transfer(from: &mut Wallet, to: &mut Wallet, amount: u32) -> Result<(), String> {
    todo!()
}

// ── Ejercicio 10 ★★★ ──────────────────────────────────────────────────────
/// Sacá del vector el `String` **más largo** (el primero ante empate) y
/// devolvé su ownership. Con el vector vacío, `None`. Sin `.clone()`.
///
/// Pista: primero encontrá el índice (préstamos inmutables) y después llamá a
/// `v.remove(i)`, que devuelve el elemento por valor. ¿Por qué no podés
/// guardar una referencia al más largo y después llamar a `remove`?
pub fn take_longest(v: &mut Vec<String>) -> Option<String> {
    todo!()
}
