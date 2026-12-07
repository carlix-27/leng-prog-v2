//! Soluciones de referencia del tema 11.

use std::ffi::{c_char, CString};
use std::sync::atomic::{AtomicU32, Ordering};

pub fn read_through_raw(x: &i32) -> i32 {
    let ptr = x as *const i32;
    // SAFETY: `ptr` viene de una referencia válida que sigue viva.
    unsafe { *ptr }
}

pub fn write_through_raw(x: &mut i32, value: i32) {
    let ptr = x as *mut i32;
    // SAFETY: `ptr` viene de un `&mut` exclusivo y vivo.
    unsafe { *ptr = value }
}

pub fn swap_raw(a: &mut i32, b: &mut i32) {
    let pa = a as *mut i32;
    let pb = b as *mut i32;
    // SAFETY: ambos punteros vienen de `&mut` válidos; además dos `&mut` vivos
    // nunca apuntan al mismo lugar.
    unsafe {
        let tmp = *pa;
        *pa = *pb;
        *pb = tmp;
    }
}

pub unsafe fn sum_unchecked(v: &[i32], indices: &[usize]) -> i32 {
    let mut total = 0;
    for &i in indices {
        // SAFETY: el contrato de la función garantiza `i < v.len()`.
        total += unsafe { *v.get_unchecked(i) };
    }
    total
}

pub fn checked_sum(v: &[i32], indices: &[usize]) -> Option<i32> {
    if indices.iter().all(|&i| i < v.len()) {
        // SAFETY: acabamos de verificar que todos los índices son válidos.
        Some(unsafe { sum_unchecked(v, indices) })
    } else {
        None
    }
}

pub fn my_split_at_mut(v: &mut [i32], mid: usize) -> (&mut [i32], &mut [i32]) {
    let len = v.len();
    assert!(mid <= len, "mid fuera de rango");
    let ptr = v.as_mut_ptr();
    // SAFETY: [0, mid) y [mid, len) están dentro del slice y no se superponen,
    // y los dos préstamos resultantes heredan el lifetime de `v`.
    unsafe {
        (
            std::slice::from_raw_parts_mut(ptr, mid),
            std::slice::from_raw_parts_mut(ptr.add(mid), len - mid),
        )
    }
}

extern "C" {
    fn abs(x: i32) -> i32;
    fn strlen(s: *const c_char) -> usize;
}

pub fn c_abs(x: i32) -> i32 {
    // SAFETY: `abs` no tiene precondiciones para un i32 (salvo i32::MIN,
    // cuyo resultado no está definido en C).
    unsafe { abs(x) }
}

pub fn c_strlen(s: &str) -> Option<usize> {
    let c = CString::new(s).ok()?;
    // SAFETY: `c` es un string terminado en '\0' que vive hasta el final de la
    // llamada (`c.as_ptr()` no debe sobrevivir a `c`).
    Some(unsafe { strlen(c.as_ptr()) })
}

static mut NEXT_TICKET: u32 = 0;

pub fn next_ticket() -> u32 {
    // SAFETY: sólo es correcto si nunca se llama desde dos hilos a la vez.
    // Leemos y escribimos por valor, sin crear referencias al static.
    unsafe {
        NEXT_TICKET += 1;
        NEXT_TICKET
    }
}

static NEXT_ATOMIC: AtomicU32 = AtomicU32::new(0);

pub fn next_ticket_atomic() -> u32 {
    NEXT_ATOMIC.fetch_add(1, Ordering::SeqCst) + 1
}

pub unsafe trait Zeroable {}

#[derive(Debug, PartialEq)]
pub struct Point {
    pub x: i32,
    pub y: i32,
}

// SAFETY: en estos tipos, todos los bytes en cero forman un valor válido.
unsafe impl Zeroable for u8 {}
unsafe impl Zeroable for i32 {}
unsafe impl Zeroable for u64 {}
unsafe impl Zeroable for f64 {}
unsafe impl Zeroable for Point {}

pub fn zeroed<T: Zeroable>() -> T {
    // SAFETY: el bound `T: Zeroable` garantiza que los ceros son un T válido.
    unsafe { std::mem::zeroed() }
}

pub fn reverse_raw(v: &mut [i32]) {
    if v.len() < 2 {
        return;
    }
    let mut left = v.as_mut_ptr();
    // SAFETY: len >= 2, así que `len - 1` es un índice válido.
    let mut right = unsafe { left.add(v.len() - 1) };
    while left < right {
        // SAFETY: left y right están dentro del slice y son distintos.
        unsafe {
            std::ptr::swap(left, right);
            left = left.add(1);
            right = right.sub(1);
        }
    }
}

// El compilador avisa (`unnecessary_transmutes`) que para esto existe
// `char::from_u32_unchecked`. Usamos `transmute` porque es el ejemplo de la clase.
#[allow(unnecessary_transmutes)]
pub unsafe fn char_unchecked(code: u32) -> char {
    // SAFETY: el contrato de la función garantiza que `code` es un char válido.
    unsafe { std::mem::transmute::<u32, char>(code) }
}

pub fn char_checked(code: u32) -> Option<char> {
    let valid = code < 0xD800 || (0xE000..=0x10FFFF).contains(&code);
    if valid {
        // SAFETY: acabamos de verificar el rango de scalar values de Unicode.
        Some(unsafe { char_unchecked(code) })
    } else {
        None
    }
}

pub fn replace_at(v: &mut [String], i: usize, new: String) -> Option<String> {
    let slot = v.get_mut(i)?;
    Some(std::mem::replace(slot, new))
}

pub fn drain_buffer(buf: &mut Vec<String>) -> Vec<String> {
    std::mem::take(buf)
}
