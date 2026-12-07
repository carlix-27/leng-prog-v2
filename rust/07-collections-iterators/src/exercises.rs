//! # 07 · Colecciones e iteradores
//!
//! Slices, `String`/`&str`, `Vec`, `HashMap` e iteradores. Cuando la consigna
//! pida "con iteradores", resolvelo con una cadena de adaptadores
//! (`iter().filter(..).map(..).sum()`) en lugar de un `for`.
#![allow(unused_variables, dead_code)]

use std::collections::HashMap;

// ── Ejercicio 1 ★ ─────────────────────────────────────────────────────────
/// **Primera palabra** (clase Rust-04): la porción de `s` hasta el primer
/// espacio, o todo `s` si no hay. Devuelve un slice prestado, sin copiar.
pub fn first_word(s: &str) -> &str {
    todo!()
}

// ── Ejercicio 2 ★ ─────────────────────────────────────────────────────────
/// Suma de los pares con un `for`.
pub fn sum_evens_loop(v: &[i32]) -> i32 {
    todo!()
}

/// La misma suma **con iteradores**: `iter`, `filter` y `sum`.
pub fn sum_evens_iter(v: &[i32]) -> i32 {
    todo!()
}

// ── Ejercicio 3 ★ ─────────────────────────────────────────────────────────
/// Invertí el slice **en el lugar** con dos índices y `v.swap(i, j)`
/// (sin `reverse`).
pub fn reverse_in_place(v: &mut [i32]) {
    todo!()
}

/// Rotá una posición a la derecha (Guía 1): `[1, 2, 3, 4, 5]` → `[5, 1, 2, 3, 4]`.
/// Con el vector vacío no hace nada.
pub fn rotate_right(v: &mut Vec<i32>) {
    todo!()
}

// ── Ejercicio 4 ★ ─────────────────────────────────────────────────────────
/// Elemento `i` o `default` si el índice no existe. Usá `v.get(i)`: nunca
/// `v[i]`, que haría *panic*.
pub fn get_or(v: &[i32], i: usize, default: i32) -> i32 {
    todo!()
}

// ── Ejercicio 5 ★★ ────────────────────────────────────────────────────────
/// **Conteo de palabras.** Separá por espacios, pasá a minúsculas y quitá los
/// signos de los bordes de cada palabra (`"¡Hola,"` → `"hola"`). Descartá las
/// palabras que queden vacías.
///
/// Pistas: `s.split_whitespace()`,
/// `w.trim_matches(|c: char| !c.is_alphanumeric())`, `to_lowercase()`,
/// `*map.entry(clave).or_insert(0) += 1`.
pub fn word_count(text: &str) -> HashMap<String, usize> {
    todo!()
}

// ── Ejercicio 6 ★★ ────────────────────────────────────────────────────────
/// **Histograma de longitudes** (Guía 1, en Rust). Para cada palabra contá sólo
/// sus letras (`c.is_alphabetic()`): `"hola,"` mide 4. Ignorá las palabras con
/// 0 letras o con más de 15. Devolvé pares `(longitud, cantidad)` ordenados
/// por longitud.
///
/// `word_length_histogram("el sol y la luna") == vec![(1, 1), (2, 2), (3, 1), (4, 1)]`
pub fn word_length_histogram(text: &str) -> Vec<(usize, usize)> {
    todo!()
}

/// Dibujalo con `#`, una línea por longitud y sin salto final:
/// `"1 | #\n2 | ##\n3 | #\n4 | #"`.
pub fn render_histogram(histogram: &[(usize, usize)]) -> String {
    todo!()
}

// ── Ejercicio 7 ★★ ────────────────────────────────────────────────────────
/// **Merge** de dos slices ordenados en un `Vec` ordenado (Guía 4 y Guía 8).
pub fn merge_sorted(a: &[i32], b: &[i32]) -> Vec<i32> {
    todo!()
}

// ── Ejercicio 8 ★★ ────────────────────────────────────────────────────────
/// **Ventas contra stock.** Procesá las ventas en orden. Si el producto existe
/// y hay stock suficiente, descontalo. Si no, no toques el stock y anotá el
/// nombre en la lista de rechazadas, que se devuelve en orden.
pub fn apply_sales(stock: &mut HashMap<String, u32>, sales: &[(&str, u32)]) -> Vec<String> {
    todo!()
}

// ── Ejercicio 9 ★★★ ───────────────────────────────────────────────────────
/// **Claves sobre un umbral** (de tus ejercicios de examen). Devolvé las claves
/// cuyo valor **supera** `threshold`, ordenadas en forma ascendente.
///
/// ```text
/// {1: 3, 2: 10, 3: 5, 4: 8, 6: 15}, threshold 7  ->  [2, 4, 6]
/// ```
/// ¿Por qué hay que ordenar, si el mapa "ya tiene" las claves en orden?
pub fn keys_above_threshold(numbers: &HashMap<i32, i32>, threshold: i32) -> Vec<i32> {
    todo!()
}

/// La misma idea con claves `String`, pero devolviendo las claves **prestadas**
/// como `&str`, sin copiar texto, y ordenadas alfabéticamente.
/// ¿De qué depende que el resultado sea válido?
pub fn names_above(scores: &HashMap<String, i32>, threshold: i32) -> Vec<&str> {
    todo!()
}

// ── Ejercicio 10 ★★★ ──────────────────────────────────────────────────────
/// Agrupá las palabras por su inicial en minúscula, conservando el orden de
/// aparición dentro de cada grupo. Ignorá las palabras vacías.
pub fn group_by_initial(words: &[&str]) -> HashMap<char, Vec<String>> {
    todo!()
}

// ── Ejercicio 11 ★★★ ──────────────────────────────────────────────────────
/// Las `k` palabras más frecuentes (con las reglas de `word_count`), ordenadas
/// por cantidad descendente y, ante empate, alfabéticamente.
/// Pista: pasá el mapa a un `Vec<(String, usize)>` y usá `sort_by` con
/// `b.1.cmp(&a.1).then(a.0.cmp(&b.0))`.
pub fn top_k_words(text: &str, k: usize) -> Vec<(String, usize)> {
    todo!()
}

// ── Ejercicio 12 ★★★ ──────────────────────────────────────────────────────
/// **Invertir un mapa**: de alumno → nota a nota → alumnos. Cada lista va
/// ordenada alfabéticamente (el orden de iteración del `HashMap` no está
/// definido).
pub fn invert(grades: &HashMap<String, u32>) -> HashMap<u32, Vec<String>> {
    todo!()
}
