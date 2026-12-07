//! # 11 · Unsafe Rust
//!
//! `unsafe` no apaga el borrow checker. Habilita cinco "superpoderes":
//! desreferenciar punteros crudos, llamar funciones `unsafe` (incluidas las de
//! FFI), acceder a `static mut`, implementar traits `unsafe` y acceder a campos
//! de `union`. En cada bloque `unsafe` dejá un comentario `// SAFETY:` que
//! explique por qué es correcto.
#![allow(unused_variables, dead_code, unused_imports)]

use std::ffi::{c_char, CString};
use std::sync::atomic::{AtomicU32, Ordering};

// ── Ejercicio 1 ★ ─────────────────────────────────────────────────────────
/// Creá un `*const i32` a partir de `x` y leelo con `*ptr` dentro de `unsafe`.
/// Crear el puntero es seguro; desreferenciarlo, no.
pub fn read_through_raw(x: &i32) -> i32 {
    todo!()
}

/// Escribí `value` a través de un `*mut i32` creado desde `x`.
pub fn write_through_raw(x: &mut i32, value: i32) {
    todo!()
}

// ── Ejercicio 2 ★ ─────────────────────────────────────────────────────────
/// Intercambiá con punteros crudos, **sin** `std::mem::swap` ni `ptr::swap`:
/// leé ambos valores y escribilos cruzados.
pub fn swap_raw(a: &mut i32, b: &mut i32) {
    todo!()
}

// ── Ejercicio 3 ★★ ────────────────────────────────────────────────────────
/// Suma `v[i]` para cada `i` de `indices`, **sin** chequear límites
/// (`get_unchecked`).
///
/// # Safety
/// Todos los índices tienen que ser `< v.len()`. Si no, el comportamiento
/// está indefinido.
pub unsafe fn sum_unchecked(v: &[i32], indices: &[usize]) -> i32 {
    todo!()
}

/// **Abstracción segura**: validá los índices y recién entonces llamá a
/// `sum_unchecked`. Con algún índice inválido devolvé `None`. Quien use esta
/// función no necesita escribir `unsafe`.
pub fn checked_sum(v: &[i32], indices: &[usize]) -> Option<i32> {
    todo!()
}

// ── Ejercicio 4 ★★ ────────────────────────────────────────────────────────
/// **`split_at_mut` a mano** (es el ejemplo clásico). Partí en `[0, mid)` y
/// `[mid, len)` y devolvé dos préstamos mutables **disjuntos**. Con slices
/// comunes (`&mut v[..mid]` y `&mut v[mid..]`) el borrow checker lo rechaza
/// (E0499), aunque es correcto.
///
/// Si `mid > v.len()`, hacé *panic* (`assert!`). Pistas: `v.as_mut_ptr()`,
/// `ptr.add(mid)`, `std::slice::from_raw_parts_mut(ptr, len)`.
pub fn my_split_at_mut(v: &mut [i32], mid: usize) -> (&mut [i32], &mut [i32]) {
    todo!()
}

// ── Ejercicio 5 ★★ ────────────────────────────────────────────────────────
// FFI: funciones de la biblioteca estándar de C. El compilador no puede
// verificar lo que pasa del otro lado, así que llamarlas es `unsafe`.
extern "C" {
    fn abs(x: i32) -> i32;
    fn strlen(s: *const c_char) -> usize;
}

/// Envolvé `abs` de C en una función segura.
pub fn c_abs(x: i32) -> i32 {
    todo!()
}

/// Longitud según `strlen` de C. Los strings de C terminan en `\0` y los de
/// Rust no: convertí con `CString::new(s)`. Si `s` contiene un `\0` interno,
/// la conversión falla: devolvé `None`.
pub fn c_strlen(s: &str) -> Option<usize> {
    todo!()
}

// ── Ejercicio 6 ★★ ────────────────────────────────────────────────────────
static mut NEXT_TICKET: u32 = 0;

/// Incrementá `NEXT_TICKET` y devolvé el valor nuevo. Acceder a un
/// `static mut` es `unsafe`: con dos hilos a la vez habría una *data race*.
pub fn next_ticket() -> u32 {
    todo!()
}

static NEXT_ATOMIC: AtomicU32 = AtomicU32::new(0);

/// La misma idea, **sin `unsafe`**: `fetch_add(1, Ordering::SeqCst)` devuelve
/// el valor anterior.
pub fn next_ticket_atomic() -> u32 {
    todo!()
}

// ── Ejercicio 7 ★★★ ───────────────────────────────────────────────────────
/// **Trait `unsafe`.** Implementarlo es una promesa que el compilador no puede
/// verificar: *un valor con todos sus bytes en cero es un valor válido del
/// tipo*. Vale para enteros y flotantes. No vale para `&T` ni `Box<T>` (un
/// puntero nulo no es válido) ni para `bool` en general.
pub unsafe trait Zeroable {}

#[derive(Debug, PartialEq)]
pub struct Point {
    pub x: i32,
    pub y: i32,
}

// Ya están declarados para que las pruebas compilen. Escribí arriba el
// comentario `// SAFETY:` que los justifica, y respondé: ¿por qué sería un
// error `unsafe impl Zeroable for &i32 {}`? ¿Y para un enum sin variante 0?
unsafe impl Zeroable for u8 {}
unsafe impl Zeroable for i32 {}
unsafe impl Zeroable for u64 {}
unsafe impl Zeroable for f64 {}
unsafe impl Zeroable for Point {}

/// Un valor en cero de cualquier tipo `Zeroable`. Pista: `std::mem::zeroed()`.
pub fn zeroed<T: Zeroable>() -> T {
    todo!()
}

// ── Ejercicio 8 ★★★ ───────────────────────────────────────────────────────
/// Invertí el slice con **dos punteros crudos** que avanzan desde los extremos
/// (`ptr.add`, `ptr.sub`, `std::ptr::swap`) hasta cruzarse.
/// Cuidado con el slice vacío: no calcules `len - 1`.
pub fn reverse_raw(v: &mut [i32]) {
    todo!()
}

// ── Ejercicio 9 ★★ ────────────────────────────────────────────────────────
// (Clase Rust-08) `std::mem::transmute` reinterpreta los bits de un valor como
// otro tipo, sin ninguna verificación.

/// Convertí con `transmute`. El compilador te va a sugerir
/// `char::from_u32_unchecked`, la función específica para esto. Podés silenciar
/// el aviso con `#[allow(unnecessary_transmutes)]`.
///
/// # Safety
/// `code` tiene que ser un *scalar value* de Unicode válido: menor que
/// `0xD800`, o entre `0xE000` y `0x10FFFF` inclusive. Un `char` con otro valor
/// es comportamiento indefinido.
pub unsafe fn char_unchecked(code: u32) -> char {
    todo!()
}

/// Abstracción segura: verificá el rango y recién entonces llamá a
/// `char_unchecked`. (En código real se usa `char::from_u32`, que hace esto.)
pub fn char_checked(code: u32) -> Option<char> {
    todo!()
}

// ── Ejercicio 10 ★★ ───────────────────────────────────────────────────────
// (Clase Rust-08) Funciones **seguras** de `std::mem` que adentro usan `unsafe`.

/// Reemplazá `v[i]` por `new` y devolvé el valor anterior **sin clonar**.
/// `let old = v[i];` no compila (E0507: no se puede mover fuera de un índice).
/// Usá `std::mem::replace`. Con `i` fuera de rango, `None` (y `new` se descarta).
pub fn replace_at(v: &mut [String], i: usize, new: String) -> Option<String> {
    todo!()
}

/// Devolvé todo el contenido de `buf` y dejalo vacío, sin clonar.
/// Usá `std::mem::take`, que deja `Default::default()` en su lugar.
pub fn drain_buffer(buf: &mut Vec<String>) -> Vec<String> {
    todo!()
}
